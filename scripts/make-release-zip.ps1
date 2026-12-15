param([string]$Out = "$env:USERPROFILE\Desktop\GotG_launcher_test\Guardian-of-the-Globe-v1.0.1-Windows-x64.zip")
$ErrorActionPreference = 'Stop'
$rel = Split-Path -Parent $PSScriptRoot
$tmp = Join-Path $env:TEMP 'gotg_rl_pack'
if (Test-Path $tmp) { Remove-Item $tmp -Recurse -Force }
New-Item $tmp -ItemType Directory | Out-Null
robocopy $rel $tmp /E /XD .git games tools Saves /XF settings.json toolpack.zip *.bak* /NFL /NDL /NJH /NJS /NP | Out-Null
New-Item (Join-Path $tmp 'Saves') -ItemType Directory | Out-Null
[IO.File]::WriteAllText((Join-Path $tmp 'Saves\readme.txt'), "Guardian of the Globe keeps memory cards, quick saves and key settings in this folder.", (New-Object Text.UTF8Encoding($false)))
$base = (Get-Item -LiteralPath $tmp).FullName.TrimEnd('\')
New-Item (Split-Path -Parent $Out) -ItemType Directory -Force | Out-Null
if (Test-Path $Out) { Remove-Item $Out -Force }
Add-Type -AssemblyName System.IO.Compression
Add-Type -AssemblyName System.IO.Compression.FileSystem
$fs = [IO.File]::Open($Out, [IO.FileMode]::Create)
$za = New-Object IO.Compression.ZipArchive($fs, [IO.Compression.ZipArchiveMode]::Create)
foreach ($f in Get-ChildItem -LiteralPath $base -Recurse -File) {
  $name = $f.FullName.Substring($base.Length).TrimStart('\').Replace('\', '/')
  [void][IO.Compression.ZipFileExtensions]::CreateEntryFromFile($za, $f.FullName, $name, [IO.Compression.CompressionLevel]::Optimal)
}
$za.Dispose(); $fs.Dispose()
$ra = [IO.Compression.ZipFile]::OpenRead($Out)
$names = @($ra.Entries | ForEach-Object { $_.FullName })
$ra.Dispose()
Write-Output ("zip: " + [Math]::Round((Get-Item $Out).Length / 1MB, 1) + " MB, entries: " + $names.Count)
Write-Output ("json top: " + ($names -contains 'recomplauncher.json') + " ; exe top: " + ($names -contains 'Guardian of the Globe.exe') + " ; Saves/readme.txt: " + ($names -contains 'Saves/readme.txt'))
Write-Output ("toolpack: " + @($names | Where-Object { $_ -like 'toolpack/*' }).Count + " ; backslash: " + @($names | Where-Object { $_ -like '*\*' }).Count + " ; suspicious: " + @($names | Where-Object { $_ -match '^(games|tools|\.git)/|\.iso$|\.bak' }).Count)
Remove-Item $tmp -Recurse -Force