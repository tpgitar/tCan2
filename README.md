# tCan2 - wxWidgets MVVM Application

A C++ project demonstrating the Model-View-ViewModel (MVVM) architectural pattern using wxWidgets for the GUI.

## Project Structure

```
tCan2/
├── include/
│   ├── Model/
│   │   └── HelloModel.h
│   ├── View/
│   │   └── MainFrame.h
│   ├── ViewModel/
│   │   └── MainViewModel.h
│   └── App.h
├── src/
│   ├── App.cpp
│   ├── HelloModel.cpp
│   ├── MainViewModel.cpp
│   └── MainFrame.cpp
├── build/
├── CMakeLists.txt
├── README.md
└── .gitignore
```

## Architecture

This project implements the **MVVM (Model-View-ViewModel)** pattern:

### Model (`include/Model/`)
- Contains the data and business logic
- `HelloModel`: Stores the hello message

### ViewModel (`include/ViewModel/`)
- Acts as the bridge between Model and View
- `MainViewModel`: Manages business logic and state, communicates between Model and View

### View (`include/View/`)
- Handles the UI and user interactions
- `MainFrame`: The main application window that displays the UI

## Requirements

- **C++17** or later
- **CMake 3.16** or later
- **wxWidgets 3.0** or later

## Building

### Linux/macOS

```bash
mkdir build
cd build
cmake ..
make
```

### Windows (with Visual Studio)

```bash
mkdir build
cd build
cmake .. -G "Visual Studio 16 2019"
cmake --build . --config Release
```

### Windows (with MinGW)

```bash
mkdir build
cd build
cmake .. -G "MinGW Makefiles"
mingw32-make
```

## Running

After building, run the executable:

- **Linux/macOS**: `./tCan2` (or `./build/tCan2`)
- **Windows**: `tCan2.exe` (or `build\Release\tCan2.exe`)

## Features

- Simple Hello World window
- Button to update the message
- MVVM architecture pattern
- Clean separation of concerns
- Easy to extend and modify

## License

MIT License - Feel free to use this project as a template for your own applications.
