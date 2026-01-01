cmake_minimum_required(VERSION 3.16.3)


project(FlappyBird VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY  "${CMAKE_SOURCE_DIR}/bin")
link_directories("${CMAKE_SOURCE_DIR}/lib")


add_compile_options(-Wall -Wextra -pedantic -Wshadow -Wconversion

-Wsign-conversion -Wnull-dereference

-Wold-style-cast -Wnon-virtual-dtor

-Wunused )



include_directories(
    
"${CMAKE_SOURCE_DIR}/include"
"${CMAKE_SOURCE_DIR}/my_headers"

)

set(SOURCES 
"${CMAKE_SOURCE_DIR}/src/game.cpp"
)


add_executable(FlappyBird ${SOURCES})


target_link_libraries(FlappyBird PRIVATE -lraylib)




