cmake_minimum_required(VERSION 4.0)
project(WIZMO)

find_package(raylib REQUIRED)

add_executable(main main.cpp)

target_link_libraries(main PRIVATE raylib)

if(APPLE)
  target_link_libraries(main PRIVATE
     "-framework IOkit"
     "-framework Cocoa"
     "-framework OpenGL")
 endif()

 if(WIN32)
   target_link_libraries(main PRIVATE
    winmm
    gdi32
    opengl32
    user32
    kernel32
    shell32
   )
  endif()
