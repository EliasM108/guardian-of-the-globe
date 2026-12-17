param([switch]$ForApp)
$ErrorActionPreference = 'Stop'
$url  = 'https://github.com/EliasM108/guardian-of-the-globe/releases/download/tools-1/toolpack.zip'
$hash = '65C2AA3653BA497A8523C0FF1673037EA0417719FC9F4EFD48DC3089AE645D3C'
$root = Split-Path $PSScriptRoot -Parent
$out  = Join-Path $root 'toolpack.zip'
$tmp  = $out + '.tmp'
try {
    [Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12
    Write-Host "Downloading $url"
    $response = [Net.WebRequest]::Create($url).GetResponse()
    $total = $response.ContentLength
    $in = $response.GetResponseStream()
    $file = [IO.File]::Create($tmp)
    try {
        $buffer = New-Object byte[] 1048576
        $done = 0L; $next = 10
        while (($n = $in.Read($buffer, 0, $buffer.Length)) -gt 0) {
            $file.Write($buffer, 0, $n)
            $done += $n
            if ($total -gt 0 -and (100 * $done / $total) -ge $next) { Write-Host "Downloaded $next%"; $next += 10 }
        }
    } finally { $file.Close(); $in.Close(); $response.Close() }
    if ((Get-FileHash -LiteralPath $tmp -Algorithm SHA256).Hash -ne $hash) { throw 'The downloaded file does not match the expected SHA256.' }
    Move-Item -LiteralPath $tmp -Destination $out -Force
} catch {
    if (Test-Path -LiteralPath $tmp) { Remove-Item -LiteralPath $tmp -Force }
    Write-Host "Download failed: $_"
    exit 1
}
& (Join-Path $PSScriptRoot 'toolpack.ps1') -Extract $out -ForApp:$ForApp
exit $LASTEXITCODE