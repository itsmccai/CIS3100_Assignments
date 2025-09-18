cmake_minimum_required(VERSION 3.20)
project(sfml_starter LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

list(APPEND CMAKE_PREFIX_PATH "/usr/local/opt/sfml@2")

# 找到 SFML 2.6，列出需要的组件
find_package(SFML 2.6 REQUIRED COMPONENTS graphics window system)

add_executable(${PROJECT_NAME} src/Game01.cpp)

# ---- 核心区别 ----
# 2.6 的包只定义了老式 target 名字：sfml-graphics sfml-window sfml-system
target_link_libraries(${PROJECT_NAME} PRIVATE sfml-graphics sfml-window sfml-system)

set_target_properties(${PROJECT_NAME} PROPERTIES
  RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
