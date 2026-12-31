param([switch]$Test,[switch]$LauncherOnly)
$ErrorActionPreference = 'Stop'
Push-Location -LiteralPath (Split-Path -Parent $PSScriptRoot)
try {
    if (!$LauncherOnly) {
        & .\native\build.cmd
        if ($LASTEXITCODE) {throw 'Native build failed'}
    }
    $locator = Join-Path (Get-Item 'Env:ProgramFiles(x86)').Value 'Microsoft Visual Studio\Installer\vswhere.exe'
    $vs = & $locator -latest -products '*' -requires Microsoft.VisualStudio.Component.Roslyn.Compiler -property installationPath
    if (!$vs) {throw 'Install the Roslyn C# compiler with Visual Studio Build Tools.'}
    $compiler = Join-Path $vs 'MSBuild\Current\Bin\Roslyn\csc.exe'
    $null=New-Item -ItemType Directory -Force release
    $common=@('/nologo','/deterministic+','/debug-','/platform:x64','/optimize+','/codepage:65001','/r:System.IO.Compression.dll',
              '/resource:native\build\engine.exe,engine','launcher\Builder.cs')
    $gui=@('/target:winexe','/win32icon:native\res\icon.ico','/resource:launcher\title.lcd,title.lcd','/r:System.Windows.Forms.dll','/r:System.Drawing.dll','launcher\Cover.cs','launcher\Pad.cs','launcher\Launcher.cs')
    & $compiler /out:release\Monkey3410.exe @gui @common
    if ($LASTEXITCODE) {throw 'Launcher build failed'}
    if ($Test) {
        $null=New-Item -ItemType Directory -Force qa
        & $compiler /define:TEST /out:qa\Install.exe @common test\Install.cs
        if ($LASTEXITCODE) {throw 'Test build failed'}
        $files=Get-ChildItem '..\..\*unkiki*v1.0[03]*\*.jar' -ErrorAction SilentlyContinue
        & .\qa\Install.exe $files.FullName
        if ($LASTEXITCODE) {throw 'Installation check failed'}
        & $compiler /define:TEST /out:qa\Launcher.exe @gui @common
        if ($LASTEXITCODE) {throw 'Test GUI build failed'}
    }
    Add-Type -AssemblyName System.IO.Compression
    $outDir = (Resolve-Path release).Path
    $package = Join-Path $outDir 'Monkey3410-Windows-x64.zip'
    $files = @('release\Monkey3410.exe','launcher\Readme.txt','launcher\History.md','launcher\Leeme.txt','launcher\Historia.md')
    $buffer = [IO.MemoryStream]::new()
    try {
        $zip = [IO.Compression.ZipArchive]::new($buffer, 'Create', $true)
        try {
            foreach ($file in $files) {
                $path = (Resolve-Path -LiteralPath $file).Path
                $entry = $zip.CreateEntry([IO.Path]::GetFileName($path))
                $entry.LastWriteTime = [DateTimeOffset]::new(2000,1,1,0,0,0,[TimeSpan]::Zero)
                $data = [IO.File]::ReadAllBytes($path)
                $stream = $entry.Open()
                try { $stream.Write($data,0,$data.Length) } finally { $stream.Dispose() }
            }
        } finally { $zip.Dispose() }
        [IO.File]::WriteAllBytes($package,$buffer.ToArray())
    } finally { $buffer.Dispose() }
    $hash = (Get-FileHash -LiteralPath $package).Hash.ToLowerInvariant()
    "$hash  $([IO.Path]::GetFileName($package))" | Set-Content -Encoding ascii -LiteralPath release\SHA256SUMS.txt
    Write-Output "$package  $hash"
} finally {Pop-Location}
