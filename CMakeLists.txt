cmake_minimum_required(VERSION 3.16)
project(Sensify LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Find Qt6
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Concurrent Charts)

# Find Eigen3
find_package(Eigen3 REQUIRED)

# Add include directories
include_directories(${EIGEN3_INCLUDE_DIR})

# Add the executable
add_executable(Sensify
    main.cpp
    MainWindow.cpp MainWindow.h
    SetupPage.cpp SetupPage.h
    ResultsPage.cpp ResultsPage.h
    AnalysisEngine.cpp AnalysisEngine.h
    ExternalModel.cpp ExternalModel.h
    Sobol.cpp Sobol.h
)

# Link libraries
target_link_libraries(Sensify
    PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Concurrent
    Qt6::Charts
    Eigen3::Eigen
)
