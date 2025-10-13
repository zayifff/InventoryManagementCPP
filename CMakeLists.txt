cmake_minimum_required(VERSION 3.16)
project(InventoryManagementSystem VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ------------------ GLOBAL INCLUDE PATHS ------------------
include_directories(
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/external/include
)

# ------------------ SUBDIRECTORIES ------------------
add_subdirectory(src)
add_subdirectory(gui/InventoryGUI)

# ------------------ LIBRARIES ------------------
# Define main library for core logic 
add_library(inventory_core
    src/Inventory.cpp
    src/Item.cpp
)

target_include_directories(inventory_core PUBLIC
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/external/include
)

# Link dependencies 
target_link_libraries(inventory_core PUBLIC)

# ------------------ MAIN CONSOLE APP  ------------------
add_executable(inventory_console src/main.cpp)
target_link_libraries(inventory_console PRIVATE inventory_core)
