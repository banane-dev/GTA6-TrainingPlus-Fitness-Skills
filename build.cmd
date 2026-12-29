@echo off
setlocal
cd /d "%~dp0"
if not exist build mkdir build
if not exist dist\mods mkdir dist\mods
for /f "tokens=*" %%I in ('"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath') do set "DEV=%%I"
if not defined DEV exit /b 1
call "%DEV%\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
powershell.exe -NoProfile -Command "Get-Content 'src\TrainingPlus.ini' | ForEach-Object {([char]34).ToString() + $_.Replace([string][char]34,([string][char]92+[char]34)) + '\r\n' + [char]34} | Set-Content -Encoding Ascii 'build\default_ini.inc'" || exit /b 1
set "CXX=/nologo /std:c++20 /utf-8 /permissive- /W4 /WX /O2 /MT /EHsc /guard:cf /Ibuild /Isrc /Fobuild\"
rc.exe /nologo /fo build\version.res src\version.rc || exit /b 1
lib /nologo /machine:x64 /def:src\vicehook.def /out:build\host_api.lib || exit /b 1
cl %CXX% /LD src\plugin.cpp build\host_api.lib build\version.res /link /OUT:build\TrainingPlus.asi /INCREMENTAL:NO /DYNAMICBASE /NXCOMPAT /GUARD:CF /OPT:REF /OPT:ICF /Brepro || exit /b 1
if exist tests\test.cpp (
  cl %CXX% tests\test.cpp /Fe:build\tests.exe /link /INCREMENTAL:NO || exit /b 1
  build\tests.exe || exit /b 1
)
copy /Y build\TrainingPlus.asi dist\mods\TrainingPlus.asi >nul || exit /b 1
copy /Y src\TrainingPlus.ini dist\mods\TrainingPlus.ini >nul || exit /b 1
