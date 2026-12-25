
cmake_minimum_required(VERSION 3.21)

project(SpotifyTrackSearchGUI VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_PREFIX_PATH "C:/Qt/6.12.1/mingw_64")


find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

qt_add_executable(SpotifyTrackSearchGUI
    tampilan/main.cpp
    tampilan/MainWindow.h
    tampilan/MainWindow.cpp
    tampilan/RuntimeChart.h
    tampilan/RuntimeChart.cpp

    src/Song.h
    src/Dataset.h
    src/SearchStrategy.h
    src/LinearSearch.h
    src/BinarySearch.h
    src/MergeSort.h

    src/Dataset.cpp
    src/LinearSearch.cpp
    src/BinarySearch.cpp
    src/MergeSort.cpp
)

target_include_directories(SpotifyTrackSearchGUI PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/tampilan
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(SpotifyTrackSearchGUI PRIVATE
    Qt6::Widgets
)

if(WIN32)
    set_target_properties(SpotifyTrackSearchGUI PROPERTIES
        WIN32_EXECUTABLE ON
    )
endif()
