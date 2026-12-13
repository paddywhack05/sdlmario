cmake_minimum_required(VERSION 3.16)
project(mario)

# set the output directory for built objects.
# This makes sure that the dynamic library goes into the build directory automatically.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

# This assumes the SDL source is available in vendored/SDL
add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)
add_subdirectory(SDL_image EXCLUDE_FROM_ALL)
# Create your game executable target as usual
#add_executable(mario main.c)
#add all c files to src
#file(GLOB_RECURSE SOURCES "src/*.c")
#add_executable(${PROJECT_NAME} ${SOURCES})
add_executable(
                ${PROJECT_NAME} 
                src/main.c src/animation.c src/camera.c src/collision.c 
                src/enemy.c src/game.c src/level.c src/marioMovement.c src/rendering.c 
                src/renderSprites.c src/textures.c src/ui.c src/mario.c
                src/power.c
                src/enemyAnimation.c
                src/tiles.c
                src/enemyData.c
                src/waterMovement.c
                src/levelEditor.c
)
if(MSVC)
  target_compile_options(${PROJECT_NAME}  PRIVATE /W4 /WX)
else()
  target_compile_options(${PROJECT_NAME}  PRIVATE -Wall -Wextra)
endif()

#add all headers to include
target_include_directories(${PROJECT_NAME} PRIVATE include)
#add imgs to build
# Will not overwrite old file with new data
file(COPY imgs DESTINATION ${CMAKE_BINARY_DIR}/Debug)
file(COPY imgs DESTINATION ${CMAKE_BINARY_DIR})
file(COPY img_cache DESTINATION ${CMAKE_BINARY_DIR}/Debug)
file(COPY img_cache DESTINATION ${CMAKE_BINARY_DIR})
file(COPY levels DESTINATION ${CMAKE_BINARY_DIR}/Debug)
file(COPY levels DESTINATION ${CMAKE_BINARY_DIR})
# Link to the actual SDL3 library.
target_link_libraries(mario PRIVATE SDL3_image::SDL3_image SDL3::SDL3)##