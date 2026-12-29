# Everyday work on Windows x64: the same tools on every run, in a folder that stays.
#
#   packaging\dev.ps1 setup               fetch what is missing (Qt, OpenSSL, FFmpeg)
#   packaging\dev.ps1 build [target ...]  configure and compile into build\
#   packaging\dev.ps1 test [-Pick regex] [-Skip regex]  run the tests, several at a time
#   packaging\dev.ps1 package             put the portable folder and ZIP into dist\
#   packaging\dev.ps1 run <program>       run something from build\ with its libraries
#
# The SDK is in ..\sdk beside the repository. Set NOVA_SDK for another place.
[CmdletBinding(PositionalBinding=$false)]
param(
    [Parameter(Mandatory,Position=0)][ValidateSet('setup','build','test','package','run')][string]$Step,
    [Parameter(Position=1)][string]$Program,
    [string]$Pick='.',
    [string]$Skip='^$',
    [ValidateRange(1,64)][int]$Jobs=4,
    [Parameter(ValueFromRemainingArguments)][string[]]$Rest
)
$ErrorActionPreference='Stop'
$root=Split-Path $PSScriptRoot -Parent
Set-Location $root
$sdk=if ($env:NOVA_SDK) {$env:NOVA_SDK} else {Join-Path (Split-Path $root -Parent) 'sdk'}
$qt="$sdk\Qt\6.8.3\msvc2022_64"
$ssl="$sdk\Qt\Tools\OpenSSLv3\Win_x64"
# The same pinned archive as in windows.ps1.
$name='ffmpeg-n8.1.4-42-g989534991c-win64-lgpl-shared-8.1'
$ff="$root\third_party\$name"

if ($Step -eq 'setup') {
    if (!(Test-Path "$qt\bin\Qt6Core.dll") -or !(Test-Path "$ssl\include\openssl\ssl.h")) {
        New-Item -ItemType Directory -Force $sdk | Out-Null
        $venv="$sdk\venv"
        if (!(Test-Path "$venv\Scripts\python.exe")) {python -m venv $venv; if ($LASTEXITCODE) {throw 'Python 3.11 or later is needed.'}}
        & "$venv\Scripts\python.exe" -m pip install --quiet 'aqtinstall==3.3.0'
        if ($LASTEXITCODE) {throw 'Could not install aqtinstall.'}
        if (!(Test-Path "$qt\bin\Qt6Core.dll")) {
            & "$venv\Scripts\python.exe" -m aqt install-qt windows desktop 6.8.3 win64_msvc2022_64 -m qtmultimedia qtshadertools -O "$sdk\Qt"
            if ($LASTEXITCODE) {throw 'Could not fetch Qt.'}
        }
        if (!(Test-Path "$ssl\include\openssl\ssl.h")) {
            & "$venv\Scripts\python.exe" -m aqt install-tool windows desktop tools_opensslv3_x64 -O "$sdk\Qt"
            if ($LASTEXITCODE) {throw 'Could not fetch OpenSSL.'}
        }
    }
    if (!(Test-Path "$ff\include\libavcodec\avcodec.h")) {
        if (!(Test-Path "$ff.zip")) {
            curl.exe --fail --location --retry 2 --max-time 600 -sS "https://github.com/FFmpeg-Builds/FFmpeg-Builds/releases/download/autobuild-2026-12-17-12-44/$name.zip" -o "$ff.zip.part"
            if ($LASTEXITCODE) {throw 'Could not fetch FFmpeg.'}
            Move-Item "$ff.zip.part" "$ff.zip"
        }
        if ((Get-FileHash "$ff.zip" -Algorithm SHA256).Hash -ne '330d6bb675635c53b0299469906856aa063ee1fc353b285898003f571ee6d2db') {throw 'The FFmpeg archive failed its integrity check.'}
        & "$env:SystemRoot\System32\tar.exe" -xf "$ff.zip" -C third_party
        if ($LASTEXITCODE) {throw 'Could not unpack FFmpeg.'}
    }
    "The tools are ready in $sdk"
    return
}
foreach ($needed in "$qt\bin\Qt6Core.dll","$ssl\include\openssl\ssl.h","$ff\include\libavcodec\avcodec.h") {
    if (!(Test-Path $needed)) {throw "Missing $needed. Run packaging\dev.ps1 setup first."}
}
$env:PATH="$ff\bin;$qt\bin;$ssl\bin;$env:PATH"
if ($Step -eq 'run') {
    $env:QT_FORCE_STDERR_LOGGING='1'
    & "$root\build\$Program" @Rest
    exit $LASTEXITCODE
}
if ($Step -eq 'test') {
    ctest --test-dir build --output-on-failure --repeat until-pass:2 --timeout 600 -j $Jobs -R $Pick -E $Skip
    exit $LASTEXITCODE
}
# The compiler's environment, from whichever Visual Studio or Build Tools is there.
$where="${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
if (!(Test-Path $where)) {throw 'Install the Visual Studio Build Tools with the C++ workload.'}
$vs=& $where -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if (!$vs) {throw 'Install the C++ workload of the Visual Studio Build Tools.'}
cmd /c "`"$vs\VC\Auxiliary\Build\vcvarsall.bat`" x64 >nul && set" | ForEach-Object {
    if ($_ -match '^([^=]+)=(.*)$') {Set-Item "env:$($matches[1])" $matches[2]}
}
$env:PATH="$vs\Common7\IDE\CommonExtensions\Microsoft\CMake\Ninja;$env:PATH"
$env:QT_DIR=$qt
if ($Step -eq 'package') {
    & "$PSScriptRoot\windows.ps1" -PackageOnly -VersionedArchive -QtRoot $qt -OpenSslRoot $ssl -FFmpegRoot $ff
    return
}
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON "-DCMAKE_PREFIX_PATH=$qt" "-DQt6_DIR=$qt\lib\cmake\Qt6" "-DOPENSSL_ROOT_DIR=$ssl" "-DFFMPEG_ROOT=$ff" -DNOVA_LITE=OFF
if ($LASTEXITCODE) {throw 'Configuring failed.'}
$targets=if ($Program) {@('--target')+@($Program)+@($Rest | Where-Object {$_})} else {@()}
cmake --build build @targets --parallel -- -k 0
exit $LASTEXITCODE
