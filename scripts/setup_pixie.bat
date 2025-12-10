@echo off
REM Setup script for Pixie Renderer 2.2.6 on Windows

set PIXIE_VERSION=2.2.6
set PIXIE_DIR=third_party\pixie

echo Setting up Pixie Renderer %PIXIE_VERSION%...

REM Create directories
if not exist %PIXIE_DIR% mkdir %PIXIE_DIR%
if not exist %PIXIE_DIR%\include mkdir %PIXIE_DIR%\include
if not exist %PIXIE_DIR%\lib mkdir %PIXIE_DIR%\lib
if not exist %PIXIE_DIR%\bin mkdir %PIXIE_DIR%\bin
if not exist %PIXIE_DIR%\shaders mkdir %PIXIE_DIR%\shaders

REM Check if Pixie already exists
if exist %PIXIE_DIR%\bin\render.exe (
    echo Pixie already installed at %PIXIE_DIR%
    goto :setup_shaders
)

REM Note: On Windows, Pixie needs to be manually compiled or installed
REM Users should download pre-compiled binaries or compile from source
echo.
echo WARNING: Pixie installation on Windows requires manual steps
echo.
echo Please follow these steps:
echo 1. Download Pixie %PIXIE_VERSION% from https://sourceforge.net/projects/pixie/
echo 2. Extract to a temporary directory
echo 3. Compile using Visual Studio (or use pre-compiled binaries if available)
echo 4. Copy files to %PIXIE_DIR%
echo    - Copy include files to %PIXIE_DIR%\include
echo    - Copy .lib files to %PIXIE_DIR%\lib
echo    - Copy .exe and .dll files to %PIXIE_DIR%\bin
echo.

:setup_shaders

REM Create example shaders
echo Creating shader files...

(
echo surface liquidMaterial^(
echo     color color = color^(0.2, 0.4, 0.8^)^;
echo     float transparency = 0.85^;
echo     float refractiveIndex = 1.33^;
echo     float reflectivity = 0.2^;
echo     float surfaceTension = 0.0728^;
echo     float viscosity = 0.001^;
echo     color absorption = color^(0.1, 0.3, 0.5^)^;
echo     color scattering = color^(0.2, 0.2, 0.2^)^;
echo ^)
echo ^{
echo     // Calculate surface normal
echo     normal Nf = faceforward^(normalize^(N^), I^)^;
echo
echo     // Calculate reflection vector
echo     vector R = reflect^(I, Nf^)^;
echo
echo     // Calculate refraction using Snell's law
echo     vector T^;
echo     float kr, kt^;
echo     fresnel^(I, Nf, refractiveIndex, kr, kt, R, T^)^;
echo
echo     // Base color
echo     Ci = color * ^(^1 - transparency^)^;
echo
echo     // Add reflection
echo     Ci += reflectivity * kr * trace^(R, "bias", 0.001^)^;
echo
echo     // Add refraction
echo     if ^(kt ^> 0^) ^{
echo         Ci += transparency * kt * trace^(T, "bias", 0.001^) * exp^(-absorption * length^(T^)^)^;
echo     ^}
echo
echo     // Transparency
echo     Oi = color^(transparency^)^;
echo
echo     // Premultiply
echo     Ci *= Oi^;
echo ^}
) > %PIXIE_DIR%\shaders\liquidMaterial.sl

echo.
echo Pixie setup script completed!
echo.
echo Note: You must manually compile Pixie on Windows
echo See: https://github.com/opencolorio/Pixie for build instructions
echo.
echo After installing Pixie, add to your environment:
echo   PATH=%CD%\%PIXIE_DIR%\bin;%%PATH%%
echo   PIXIE_ROOT=%CD%\%PIXIE_DIR%
echo.

pause