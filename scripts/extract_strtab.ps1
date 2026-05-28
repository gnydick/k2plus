# Extract the Cython __pyx_string_tab from a stripped 32-bit-LE ELF shared
# object, by direct binary scan. Output: TSV of slot_addr<TAB>str_addr<TAB>len<TAB>string
#
# Cython 0.29.x __pyx_string_tab entry layout (32-bit ARM/LE):
#   { PyObject **target;  // 4B: vaddr in .bss/.data (the DAT_xxxxxx slot)
#     const char *s;      // 4B: vaddr in .rodata (the C string)
#     Py_ssize_t  n;      // 4B: string length (no NUL counted)
#     const char *enc;    // 4B: usually 0
#     uint8_t is_unicode, is_str, intern;   // 3B flags
#     // pad to 4B }
#
# Approach: walk .rodata, harvest NUL-terminated printable-ASCII strings (≥3
# chars). For each (vaddr V, length L), find every 4-byte LE occurrence of V
# in the file. At each match, verify the 4 bytes AFTER == L and the 4 bytes
# BEFORE point into .data/.bss. Emit (slot, string).
param(
    [Parameter(Mandatory=$true)][string]$In,
    [Parameter(Mandatory=$true)][string]$Out
)
$bytes = [System.IO.File]::ReadAllBytes($In)
$N = $bytes.Length

function U32([int]$off) { return [BitConverter]::ToUInt32($bytes, $off) }
function U16([int]$off) { return [BitConverter]::ToUInt16($bytes, $off) }

# ELF header
$e_shoff     = U32 0x20
$e_shentsize = U16 0x2E
$e_shnum     = U16 0x30
$e_shstrndx  = U16 0x32

# section name string table (.shstrtab)
$shstrtab_hdr = $e_shoff + ($e_shstrndx * $e_shentsize)
$shstrtab_off = U32 ($shstrtab_hdr + 0x10)
$shstrtab_sz  = U32 ($shstrtab_hdr + 0x14)

function GetSecName([int]$nameOff) {
    $p = $shstrtab_off + $nameOff
    $end = $p
    while ($end -lt $N -and $bytes[$end] -ne 0) { $end++ }
    return [System.Text.Encoding]::ASCII.GetString($bytes, $p, $end - $p)
}

# walk section headers; find .rodata, .data, .bss
$rodata_off=0; $rodata_size=0; $rodata_vaddr=0
$data_vaddr=0; $data_size=0
$bss_vaddr=0;  $bss_size=0
for ($i = 0; $i -lt $e_shnum; $i++) {
    $h = $e_shoff + $i * $e_shentsize
    $name = GetSecName (U32 $h)
    $vaddr = U32 ($h + 0x0C)
    $off   = U32 ($h + 0x10)
    $size  = U32 ($h + 0x14)
    switch ($name) {
        ".rodata" { $rodata_off=$off; $rodata_size=$size; $rodata_vaddr=$vaddr }
        ".data"   { $data_vaddr=$vaddr; $data_size=$size }
        ".bss"    { $bss_vaddr=$vaddr;  $bss_size=$size }
    }
}
Write-Output ("ELF sections: .rodata @0x{0:x} (vaddr 0x{1:x}, {2} B); .data @vaddr 0x{3:x}+{4}; .bss @vaddr 0x{5:x}+{6}" -f $rodata_off, $rodata_vaddr, $rodata_size, $data_vaddr, $data_size, $bss_vaddr, $bss_size)
$rodata_end = $rodata_off + $rodata_size
$slot_lo = $data_vaddr
$slot_hi = $bss_vaddr + $bss_size

# 1) harvest strings in .rodata: NUL-terminated runs of printable ASCII >= 3 chars
$strings = New-Object 'System.Collections.Generic.Dictionary[uint32,object]'  # vaddr -> @{Len, Off, Text}
$p = $rodata_off
$start = -1
while ($p -lt $rodata_end) {
    $b = $bytes[$p]
    $printable = ($b -ge 0x20 -and $b -lt 0x7F) -or $b -eq 0x09
    if ($printable) {
        if ($start -lt 0) { $start = $p }
    } else {
        if ($start -ge 0 -and $b -eq 0) {
            $len = $p - $start
            if ($len -ge 3) {
                $vaddr = [uint32]($rodata_vaddr + ($start - $rodata_off))
                if (-not $strings.ContainsKey($vaddr)) {
                    $strings[$vaddr] = @{
                        Len  = $len
                        Off  = $start
                        Text = [System.Text.Encoding]::ASCII.GetString($bytes, $start, $len)
                    }
                }
            }
        }
        $start = -1
    }
    $p++
}
Write-Output ("harvested {0} candidate strings from .rodata" -f $strings.Count)

# 2) for each string vaddr V, find all 4-byte LE occurrences in the whole file
# Building a lookup of "first byte" indexes is much faster than scanning per-string.
# For efficiency: walk the entire file once, at every 4-aligned position, read u32;
# if it matches a known V, validate as table entry.
$lines = New-Object 'System.Collections.Generic.List[string]'
$lines.Add("# slot_addr_hex`tstring_addr_hex`tlength`tstring")
$found = 0
$step = 4   # struct fields are 4-aligned
for ($p = 0; $p -lt ($N - 8); $p += $step) {
    $v = [BitConverter]::ToUInt32($bytes, $p)
    if (-not $strings.ContainsKey($v)) { continue }
    # candidate: P points at the `s` field of an entry; (P-4) is target, (P+4) is length
    if ($p -lt 4) { continue }
    $slot = [BitConverter]::ToUInt32($bytes, $p - 4)
    if ($slot -lt $slot_lo -or $slot -gt $slot_hi) { continue }
    $len  = [BitConverter]::ToUInt32($bytes, $p + 4)
    $info = $strings[$v]
    if ($len -ne $info.Len) { continue }
    $safe = $info.Text -replace '\\', '\\\\' -replace "`t", '\t' -replace "`n", '\n' -replace "`r", '\r'
    $lines.Add(("0x{0:x8}`t0x{1:x8}`t{2}`t{3}" -f $slot, $v, $len, $safe))
    $found++
}
[System.IO.File]::WriteAllLines($Out, $lines, [System.Text.UTF8Encoding]::new($false))
Write-Output ("wrote {0} entries -> {1}" -f $found, $Out)
