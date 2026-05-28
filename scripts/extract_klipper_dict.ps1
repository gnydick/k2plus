# Extract the embedded zlib-compressed Klipper data dictionary from an MCU .bin.
# Klipper stores out/klipper.dict (zlib JSON) inside the firmware so it can serve
# it to the host on `identify`. zlib stream = 2-byte header (0x78 0x9c/0xda/0x01)
# + raw DEFLATE + 4-byte adler32. .NET DeflateStream handles the raw DEFLATE part.
#
# Usage: powershell -File extract_klipper_dict.ps1 <input.bin> [out.json]
param(
    [Parameter(Mandatory=$true)][string]$InFile,
    [string]$OutFile
)
Add-Type -AssemblyName System.IO.Compression | Out-Null
$data = [System.IO.File]::ReadAllBytes($InFile)

function Try-Inflate([byte[]]$buf, [int]$start) {
    try {
        $ms = New-Object System.IO.MemoryStream
        $ms.Write($buf, $start + 2, $buf.Length - $start - 2)   # skip 2-byte zlib header
        $ms.Position = 0
        $ds = New-Object System.IO.Compression.DeflateStream($ms, [System.IO.Compression.CompressionMode]::Decompress)
        $out = New-Object System.IO.MemoryStream
        $ds.CopyTo($out)
        return $out.ToArray()
    } catch { return $null }
}

$best = $null
for ($i = 0; $i -lt $data.Length - 2; $i++) {
    if ($data[$i] -ne 0x78) { continue }
    $h2 = $data[$i+1]
    if ($h2 -ne 0x9c -and $h2 -ne 0xda -and $h2 -ne 0x01) { continue }
    $res = Try-Inflate $data $i
    if ($res -ne $null -and $res.Length -gt 200) {
        $txt = [System.Text.Encoding]::ASCII.GetString($res)
        if ($txt[0] -eq '{' -or $txt.Contains('commands')) {
            Write-Output ("FOUND zlib dict at offset 0x{0:X} -> {1} bytes inflated" -f $i, $res.Length)
            $best = $txt
            break
        }
    }
}

if ($best -eq $null) { Write-Output "No Klipper dictionary found."; exit 1 }
if ($OutFile) { [System.IO.File]::WriteAllText($OutFile, $best); Write-Output "wrote $OutFile" }
else { Write-Output $best }
