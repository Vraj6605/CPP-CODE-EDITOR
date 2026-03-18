cmake_minimum_required(VERSION 3.16)
project(CollaborativeCodeEditor VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler flags
if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

# Find required packages
find_package(PkgConfig REQUIRED)
find_package(ncursesw REQUIRED)

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR})

# Source files
set(SOURCES
    main.cpp
    editor/TextEditor.cpp
    syntax/SyntaxHighlighter.cpp
    network/WebSocketServer.cpp
)

# Header files
set(HEADERS
    editor/TextEditor.h
    syntax/SyntaxHighlighter.h
    network/WebSocketServer.h
)

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Link libraries
if(UNIX)
    target_link_libraries(${PROJECT_NAME} PRIVATE 
        ncursesw 
        pthread
        nlohmann_json::nlohmann_json
    )
elseif(WIN32)
    target_link_libraries(${PROJECT_NAME} PRIVATE 
        pdcurses
        ws2_32
        nlohmann_json::nlohmann_json
    )
endif()

# Installation
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION bin
)

# Copy sample files
install(FILES README.md
    DESTINATION share/${PROJECT_NAME}
    OPTIONAL
)

# Custom target for running
add_custom_target(run
    COMMAND ${PROJECT_NAME}
    DEPENDS ${PROJECT_NAME}
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    COMMENT "Running the Collaborative Code Editor"
)

# Testing (optional)
enable_testing()

# Add tests if they exist
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/tests)
    add_subdirectory(tests)
endif()

# Documentation (optional)
find_package(Doxygen QUIET)
if(DOXYGEN_FOUND)
    set(DOXYGEN_INPUT_DIR ${CMAKE_CURRENT_SOURCE_DIR})
    set(DOXYGEN_OUTPUT_DIR ${CMAKE_CURRENT_BINARY_DIR}/docs)
    
    configure_file(${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile.in 
                   ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile @ONLY)
    
    add_custom_target(docs
        ${DOXYGEN_EXECUTABLE} ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile
        WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
        COMMENT "Generating API documentation with Doxygen" VERBATIM
    )
endif()
