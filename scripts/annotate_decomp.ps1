# Annotate a directory of stripped-Cython decomp .c files with identifier
# strings recovered from the __pyx_string_tab map.
#
# Reads a TSV of: slot_addr_hex \t str_addr_hex \t length \t string
# For every DAT_xxxxxxxx that matches a slot in the map, inserts an inline
# comment /*=<string>*/. Output goes to a new directory (the originals are
# untouched as immutable evidence).
#
# Usage:
#   annotate_decomp.ps1 -StrtabTsv <map.tsv> -InDir <decomp_dir> -OutDir <annotated_dir>
param(
    [Parameter(Mandatory=$true)][string]$StrtabTsv,
    [Parameter(Mandatory=$true)][string]$InDir,
    [Parameter(Mandatory=$true)][string]$OutDir
)
if (-not (Test-Path $OutDir)) { New-Item -ItemType Directory $OutDir -Force | Out-Null }

# Build slot_addr (lowercase, no 0x, 8-hex) -> string map
$map = @{}
Get-Content $StrtabTsv -Encoding UTF8 | ForEach-Object {
    if ($_ -match '^\s*#' -or $_ -eq '') { return }
    $parts = $_ -split "`t"
    # Columns: slot_ghidra(0) slot_elf(1) str_addr(2) length(3) string(4)
    if ($parts.Length -lt 5) { return }
    $slot = $parts[0].Trim().ToLower() -replace '^0x',''
    $slot = $slot.PadLeft(8, '0')
    $str  = $parts[4]
    if (-not $map.ContainsKey($slot)) { $map[$slot] = $str }
}
Write-Output ("loaded {0} DAT->string entries" -f $map.Count)

# Process every .c file
$files = Get-ChildItem -Path $InDir -Filter *.c -File
$annotatedFiles = 0
$annotatedRefs = 0
foreach ($f in $files) {
    $text = [System.IO.File]::ReadAllText($f.FullName)
    $newText = [regex]::Replace($text, 'DAT_([0-9a-fA-F]{8})', {
        param($m)
        $hex = $m.Groups[1].Value.ToLower()
        if ($map.ContainsKey($hex)) {
            $s = $map[$hex] -replace '\*/', '*\/' -replace "`r?`n", '\n'
            if ($s.Length -gt 60) { $s = $s.Substring(0, 57) + '...' }
            $script:annotatedRefs++
            "DAT_$hex/*=$s*/"
        } else {
            $m.Value
        }
    })
    [System.IO.File]::WriteAllText((Join-Path $OutDir $f.Name), $newText, [System.Text.Encoding]::UTF8)
    if ($newText -ne $text) { $annotatedFiles++ }
}
Write-Output ("annotated {0} files ({1} DAT refs) -> {2}" -f $annotatedFiles, $annotatedRefs, $OutDir)
