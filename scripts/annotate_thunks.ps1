# Annotate a directory of decomp .c files with PLT thunk → CPython API names.
#
# Reads a TSV of: fun_addr \t resolved_name \t ... (the rest are notes).
# For every FUN_xxxxxxxx that matches a thunk, inserts an inline comment
# /*=Py_API_name*/. Output goes to a new directory (originals untouched).
#
# Usage:
#   annotate_thunks.ps1 -ThunksTsv <map.tsv> -InDir <decomp_dir> -OutDir <annotated_dir>
param(
    [Parameter(Mandatory=$true)][string]$ThunksTsv,
    [Parameter(Mandatory=$true)][string]$InDir,
    [Parameter(Mandatory=$true)][string]$OutDir
)
if (-not (Test-Path $OutDir)) { New-Item -ItemType Directory $OutDir -Force | Out-Null }

# Build FUN_addr (lowercase, 8 hex) -> name map
$map = @{}
Get-Content $ThunksTsv -Encoding UTF8 | ForEach-Object {
    if ($_ -match '^\s*#' -or $_ -eq '' -or $_ -match '^fun_addr\s') { return }
    $parts = $_ -split "`t"
    if ($parts.Length -lt 2) { return }
    $addr = $parts[0].Trim().ToLower() -replace '^0x',''
    $addr = $addr.PadLeft(8, '0')
    $name = $parts[1].Trim()
    if ($name -and -not $map.ContainsKey($addr)) { $map[$addr] = $name }
}
Write-Output ("loaded {0} FUN->name entries" -f $map.Count)

$files = Get-ChildItem -Path $InDir -Filter *.c -File
$annotatedFiles = 0
$annotatedRefs = 0
foreach ($f in $files) {
    $text = [System.IO.File]::ReadAllText($f.FullName)
    # Match only call-site uses: FUN_xxxxxxxx followed by `(` to avoid hitting
    # address-only references in comments. The annotation goes between the
    # symbol and the open paren.
    $newText = [regex]::Replace($text, 'FUN_([0-9a-fA-F]{8})(?=\()', {
        param($m)
        $hex = $m.Groups[1].Value.ToLower()
        if ($map.ContainsKey($hex)) {
            $script:annotatedRefs++
            "FUN_$hex/*=$($map[$hex])*/"
        } else {
            $m.Value
        }
    })
    [System.IO.File]::WriteAllText((Join-Path $OutDir $f.Name), $newText, [System.Text.Encoding]::UTF8)
    if ($newText -ne $text) { $annotatedFiles++ }
}
Write-Output ("annotated {0} files ({1} FUN call sites) -> {2}" -f $annotatedFiles, $annotatedRefs, $OutDir)
