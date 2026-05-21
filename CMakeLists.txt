cmake_minimum_required(VERSION 3.16)
project(tCan2 VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find wxWidgets - works with vcpkg
find_package(wxWidgets REQUIRED COMPONENTS core base)
include(${wxWidgets_USE_FILE})

# Project sources
set(SOURCES
    src/App.cpp
    src/HelloModel.cpp
    src/MainViewModel.cpp
    src/MainFrame.cpp
    src/DBCParser.cpp
    src/DBCModel.cpp
)

set(HEADERS
    include/App.h
    include/Model/HelloModel.h
    include/Model/DBCParser.h
    include/Model/DBCModel.h
    include/ViewModel/MainViewModel.h
    include/View/MainFrame.h
)

# Create executable
add_executable(tCan2 ${SOURCES} ${HEADERS})

# Include directories
target_include_directories(tCan2 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Link wxWidgets libraries
target_link_libraries(tCan2 PRIVATE ${wxWidgets_LIBRARIES})

# Platform-specific settings
if(MSVC)
    # Visual Studio settings
    set_target_properties(tCan2 PROPERTIES WIN32_EXECUTABLE ON)
    target_compile_options(tCan2 PRIVATE /W4)
elseif(APPLE)
    # macOS settings
    set_target_properties(tCan2 PROPERTIES MACOSX_BUNDLE ON)
else()
    # Linux and other Unix-like systems
    target_compile_options(tCan2 PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Installation
install(TARGETS tCan2 DESTINATION bin)
