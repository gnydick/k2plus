# Extract Cython __pyx_string_tab from a PIE 32-bit-LE ARM shared object by
# walking .rel.dyn dynamic relocations.
#
# Why this works: each __pyx_string_tab[] entry has
#     { PyObject **target;  // slot in .bss   (needs R_ARM_ABS32/RELATIVE reloc)
#       const char  *s;     // ptr in .rodata (needs R_ARM_ABS32/RELATIVE reloc)
#       Py_ssize_t   n;     // static length, no reloc
#       const char  *enc;   // NULL, no reloc
#       ...flags... }
# So an entry shows up as TWO adjacent relocations at file-offset O and O+4
# with addends pointing into .bss/.data and .rodata respectively, with a
# static 4-byte length at O+8.
#
# Image is PIE → all R_ARM_RELATIVE addends are the target vaddrs directly.
# (Ghidra rebases the image by +0x10000 when displaying, but we work in raw
# ELF vaddrs here. We translate to Ghidra form on output by adding 0x10000.)
param(
    [Parameter(Mandatory=$true)][string]$In,
    [Parameter(Mandatory=$true)][string]$Out
)
$bytes = [System.IO.File]::ReadAllBytes($In)
function U32([int]$o){[BitConverter]::ToUInt32($bytes,$o)}
function U16([int]$o){[BitConverter]::ToUInt16($bytes,$o)}

# section header table walk
$shoff=U32 0x20; $shents=U16 0x2E; $shnum=U16 0x30; $shstrndx=U16 0x32
$shstrtab_off = U32 ($shoff + $shstrndx*$shents + 0x10)
function GetSecName([int]$nameOff){
  $p=$shstrtab_off+$nameOff; $e=$p
  while($e -lt $bytes.Length -and $bytes[$e] -ne 0){$e++}
  [System.Text.Encoding]::ASCII.GetString($bytes,$p,$e-$p)
}
$sections = New-Object 'System.Collections.Generic.List[object]'
for($i=0;$i -lt $shnum;$i++){
  $h=$shoff+$i*$shents
  $name = GetSecName(U32 $h)
  $sections.Add(@{ Name=$name; Type=(U32($h+4)); Vaddr=(U32($h+0xC)); FileOff=(U32($h+0x10)); Size=(U32($h+0x14)) }) | Out-Null
}
$rodata = $sections | Where-Object { $_.Name -eq '.rodata' } | Select-Object -First 1
$reldyn = $sections | Where-Object { $_.Name -eq '.rel.dyn' } | Select-Object -First 1
$bss    = $sections | Where-Object { $_.Name -eq '.bss' } | Select-Object -First 1
$data   = $sections | Where-Object { $_.Name -eq '.data' } | Select-Object -First 1
$got    = $sections | Where-Object { $_.Name -eq '.got' } | Select-Object -First 1
Write-Output ("sections: .rodata 0x{0:x}+{1}; .data 0x{2:x}+{3}; .bss 0x{4:x}+{5}; .rel.dyn @file 0x{6:x} ({7} bytes)" -f $rodata.Vaddr,$rodata.Size,$data.Vaddr,$data.Size,$bss.Vaddr,$bss.Size,$reldyn.FileOff,$reldyn.Size)

# vaddr→file offset
function V2F([uint32]$v){
  foreach($s in $sections){
    if($s.Type -eq 8){ continue }  # SHT_NOBITS = .bss; no file bytes
    if($v -ge $s.Vaddr -and $v -lt ($s.Vaddr + $s.Size)){
      return [int]($s.FileOff + ($v - $s.Vaddr))
    }
  }
  return -1
}

# ranges
$rodata_lo = $rodata.Vaddr
$rodata_hi = $rodata.Vaddr + $rodata.Size
$bss_lo    = $got.Vaddr            # include .got + .data + .bss (any RW global)
$bss_hi    = $bss.Vaddr + $bss.Size

# read all relocations: entry = (r_offset u32, r_info u32), 8 bytes each
$relCount = $reldyn.Size / 8
$relOffsets = New-Object 'System.Collections.Generic.List[uint32]'
for($i=0; $i -lt $relCount; $i++){
  $h = [int]$reldyn.FileOff + $i*8
  $rOff = U32 $h
  $rInfo = U32 ($h+4)
  $rType = $rInfo -band 0xFF
  # type 23 = R_ARM_RELATIVE, type 2 = R_ARM_ABS32 (with sym=0 acts like RELATIVE)
  if ($rType -eq 23 -or $rType -eq 2){
    $relOffsets.Add([uint32]$rOff) | Out-Null
  }
}
Write-Output ("relocations of interest: {0} / {1}" -f $relOffsets.Count, $relCount)

# Build a fast lookup of r_offset -> addend; use hex-string keys to avoid uint32 hashtable quirks
$relAddend = @{}
foreach($v in $relOffsets){
  $f = V2F $v
  if ($f -ge 0){ $relAddend[("{0:x8}" -f $v)] = U32 $f }
}
Write-Output ("relAddend entries: {0}" -f $relAddend.Count)
# Probe: does the known pair exist?
$probeA = "{0:x8}" -f 0x14a2a8
$probeB = "{0:x8}" -f 0x14a2ac
Write-Output ("probe lookup A=0x{0:x8}: present={1}; B=0x{2:x8}: present={3}" -f 0x14a2a8, $relAddend.ContainsKey($probeA), 0x14a2ac, $relAddend.ContainsKey($probeB))
if ($relAddend.ContainsKey($probeA)){ Write-Output ("  addend A: 0x{0:x8}" -f [uint32]$relAddend[$probeA]) }
if ($relAddend.ContainsKey($probeB)){ Write-Output ("  addend B: 0x{0:x8}" -f [uint32]$relAddend[$probeB]) }

# Helpers to read a NUL-terminated ASCII string at a given vaddr
function ReadStrAt([uint32]$vaddr,[int]$maxLen=256){
  $f = V2F $vaddr
  if ($f -lt 0){ return $null }
  $e = $f
  while($e -lt $bytes.Length -and $bytes[$e] -ne 0 -and ($e - $f) -lt $maxLen){ $e++ }
  if ($e -eq $f){ return "" }
  return [System.Text.Encoding]::ASCII.GetString($bytes,$f,$e-$f)
}

# Iterate every 4-aligned vaddr in the data/bss range; if relocated AND v+4 also relocated,
# check addend ranges and length to confirm a __pyx_string_tab entry. Explicit while loop.
$lines = New-Object 'System.Collections.Generic.List[string]'
$lines.Add("# slot_addr_ghidra`tslot_addr_elf`tstring_addr_elf`tlength`tstring")
$emitted = 0
$startV = if ($got){ [uint32]$got.Vaddr } else { [uint32]$data.Vaddr }
$endV   = [uint32]($bss.Vaddr + $bss.Size)
Write-Output ("scanning vaddr 0x{0:x8} .. 0x{1:x8}" -f $startV, $endV)
$v = $startV
$iter = 0
$hasKa = 0
$hasBoth = 0
while ($v -lt $endV){
  $thisV = $v
  $v = [uint32]($v + 4)  # increment FIRST so any continue still advances
  $iter++
  $ka = "{0:x8}" -f $thisV
  $kb = "{0:x8}" -f ([uint32]($thisV + 4))
  if (-not $relAddend.ContainsKey($ka)){ continue }
  $hasKa++
  if (-not $relAddend.ContainsKey($kb)){ continue }
  $hasBoth++
  $addA = [uint32]$relAddend[$ka]
  $addB = [uint32]$relAddend[$kb]
  if ($addA -lt $bss_lo -or $addA -ge $bss_hi){ continue }
  if ($addB -lt $rodata_lo -or $addB -ge $rodata_hi){ continue }
  $lenOff = V2F ($thisV + 8)
  if ($lenOff -lt 0){ continue }
  $declaredLen = U32 $lenOff
  $s = ReadStrAt $addB
  if ($s -eq $null -or $s.Length -eq 0){ continue }
  # Accept either Cython 0.29.x convention (n = strlen) or 3.x (n = strlen + 1 = sizeof).
  if ($declaredLen -ne $s.Length -and $declaredLen -ne ($s.Length + 1)){ continue }
  $safe = $s -replace '\\','\\\\' -replace "`t",'\t' -replace "`n",'\n' -replace "`r",'\r'
  $ghidraAddr = [uint32]($addA + 0x10000)
  $lines.Add(("0x{0:x8}`t0x{1:x8}`t0x{2:x8}`t{3}`t{4}" -f $ghidraAddr, $addA, $addB, $declaredLen, $safe))
  $emitted++
}
Write-Output ("loop iters: {0} ; ka-hit: {1} ; both-hit: {2} ; emitted: {3}" -f $iter, $hasKa, $hasBoth, $emitted)
[System.IO.File]::WriteAllLines($Out, $lines, [System.Text.UTF8Encoding]::new($false))
Write-Output ("wrote {0} entries -> {1}" -f $emitted, $Out)
