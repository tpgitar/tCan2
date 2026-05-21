# Building tCan2 with vcpkg

## Installation Status

wxWidgets and dependencies are currently being installed via vcpkg. This can take 20-40 minutes depending on your system.

The installation includes:
- egl-registry
- expat
- libjpeg-turbo
- liblzma
- libpng
- libwebp
- nanosvg
- opengl
- opengl-registry
- pcre2
- tiff
- vcpkg-cmake
- vcpkg-cmake-config
- wxwidgets (3.3.1)
- zlib

## Once Installation Completes

### Option 1: Using PowerShell (Recommended)
```powershell
cd e:\Tomek\Cpp\tCan2
.\build.ps1
```

### Option 2: Using Batch
```cmd
cd e:\Tomek\Cpp\tCan2
build.bat
```

### Option 3: Manual CMake
```powershell
cd e:\Tomek\Cpp\tCan2
mkdir build -Force
cd build

cmake .. -G "Visual Studio 17 2022" `
    -DCMAKE_TOOLCHAIN_FILE="C:/vcpkg/scripts/buildsystems/vcpkg.cmake" `
    -DCMAKE_BUILD_TYPE=Release

cmake --build . --config Release
```

## Running the Application

After successful build, the executable will be at:
```
e:\Tomek\Cpp\tCan2\build\Release\tCan2.exe
```

Run it with:
```powershell
.\build\Release\tCan2.exe
```

## Troubleshooting

### wxWidgets not found
- Ensure vcpkg installation completed successfully
- Verify vcpkg is installed at `C:\vcpkg`
- Check that the toolchain file exists at `C:\vcpkg\scripts\buildsystems\vcpkg.cmake`

### Build errors
- Clear the build directory and try again:
  ```powershell
  Remove-Item build -Recurse -Force
  .\build.ps1
  ```

### Check vcpkg installation status
```powershell
C:\vcpkg\vcpkg list wxwidgets
```

## Notes

- The MVVM architecture separates concerns into Model, ViewModel, and View layers
- The project uses C++17 standard
- wxWidgets provides cross-platform GUI support (Windows, macOS, Linux)
