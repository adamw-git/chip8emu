# Set the minimum version of cmake that can be used
cmake_minimum_required(VERSION 3.5)

# Set the project name
project (chip8emu)

# Set SOURCES variable (nvm because i want to set source in add_executable explicitly)
# set(SOURCES
#     src/main.cpp
#     src/emu.cpp
# )

# Add an executable with these source files
add_executable(chip8emu
    src/main.cpp
    src/emu.cpp
    src/graphics.cpp
    )

# Set directories that should be included in the build command for this target
target_include_directories(chip8emu
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)


# The following is used to include the SDL2 library (used for graphics)
find_package(SDL2 REQUIRED)

target_include_directories(chip8emu
    PRIVATE
        ${SDL2_INCLUDE_DIRS}
)

target_link_libraries(chip8emu
    PRIVATE
        ${SDL2_LIBRARIES}
)