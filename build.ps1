# Build script for tCan2 project with vcpkg integration

Write-Host "Building tCan2 project..." -ForegroundColor Green

# Navigate to script directory
$projectRoot = Split-Path -Parent $MyInvocation.MyCommand.Path
Set-Location $projectRoot

# Create build directory if it doesn't exist
if (-not (Test-Path "build")) {
    New-Item -ItemType Directory -Name "build" | Out-Null
}
Set-Location build

Write-Host "Configuring with CMake..." -ForegroundColor Yellow

# Configure with vcpkg toolchain
$vcpkgToolchain = "C:/vcpkg/scripts/buildsystems/vcpkg.cmake"

if (-not (Test-Path $vcpkgToolchain)) {
    Write-Host "Error: vcpkg toolchain not found at $vcpkgToolchain" -ForegroundColor Red
    Write-Host "Make sure vcpkg is installed at C:\vcpkg" -ForegroundColor Red
    exit 1
}

cmake .. -G "Visual Studio 17 2022" -DCMAKE_TOOLCHAIN_FILE=$vcpkgToolchain -DCMAKE_BUILD_TYPE=Release

if ($LASTEXITCODE -eq 0) {
    Write-Host "Configuration completed successfully!" -ForegroundColor Green
    Write-Host ""
    Write-Host "Building project..." -ForegroundColor Yellow
    
    cmake --build . --config Release
    
    if ($LASTEXITCODE -eq 0) {
        Write-Host ""
        Write-Host "Build completed successfully!" -ForegroundColor Green
        $exePath = Join-Path (Get-Location) "Release\tCan2.exe"
        Write-Host "Executable: $exePath" -ForegroundColor Cyan
        Write-Host ""
        Write-Host "To run the application, use:" -ForegroundColor Yellow
        Write-Host "  & '$exePath'" -ForegroundColor Cyan
    } else {
        Write-Host "Build failed with error code $LASTEXITCODE" -ForegroundColor Red
    }
} else {
    Write-Host "Configuration failed with error code $LASTEXITCODE" -ForegroundColor Red
    Write-Host "Make sure wxWidgets is installed and vcpkg toolchain path is correct" -ForegroundColor Red
}
