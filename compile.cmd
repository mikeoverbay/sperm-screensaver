@echo off
REM Build screensaver DLL
setlocal enabledelayedexpansion

REM Set up Visual Studio environment
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"

REM Go to project directory
cd /d "C:\!_Cluster\Project1"

REM Clean old build
if exist "x64\Release" rmdir /s /q "x64\Release"

REM Build using MSBuild
echo Building Project1.vcxproj...
"C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe" ^
    Project1.vcxproj ^
    /p:Configuration=Release ^
    /p:Platform=x64 ^
    /p:PlatformToolset=v145 ^
    /v:normal

REM Check if build succeeded
if exist "x64\Release\Project1.dll" (
    echo.
    echo BUILD SUCCESS!
    echo DLL created at: C:\!_Cluster\Project1\x64\Release\Project1.dll
    echo.
    echo Renaming to .scr file...
    cd "x64\Release"
    ren Project1.dll Project1.scr
    echo.
    echo SCR file created: C:\!_Cluster\Project1\x64\Release\Project1.scr
    echo.
    echo Ready to test! Run: C:\!_Cluster\Project1\x64\Release\Project1.scr /s
) else (
    echo BUILD FAILED - DLL not found
    exit /b 1
)

pause
