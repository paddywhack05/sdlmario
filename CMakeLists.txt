cmake_minimum_required(VERSION 3.16)
project(mario)

# set the output directory for built objects.
# This makes sure that the dynamic library goes into the build directory automatically.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")


add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)
add_subdirectory(SDL_image EXCLUDE_FROM_ALL)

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
  target_compile_options(${PROJECT_NAME}  PRIVATE /W4)
  elseif(WIN32)#mingw
  target_compile_options(${PROJECT_NAME} PRIVATE -g -Wall -Wextra)
else()
  target_compile_options(${PROJECT_NAME} PRIVATE -g -Wall -Wextra -fsanitize=address,undefined)
  target_link_options(${PROJECT_NAME} PRIVATE -fsanitize=address,undefined)
endif()

#add all headers to include
target_include_directories(${PROJECT_NAME} PRIVATE include)
#add imgs to build
# Will not overwrite old file with new data
#file(COPY imgs DESTINATION ${CMAKE_BINARY_DIR}/Debug)
#file(COPY imgs DESTINATION ${CMAKE_BINARY_DIR})
#file(COPY img_cache DESTINATION ${CMAKE_BINARY_DIR}/Debug)
#file(COPY img_cache DESTINATION ${CMAKE_BINARY_DIR})
#file(COPY levels DESTINATION ${CMAKE_BINARY_DIR}/Debug)
#file(COPY levels DESTINATION ${CMAKE_BINARY_DIR})

#should work no matter what mode cmake is in
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_SOURCE_DIR}/imgs" "$<TARGET_FILE_DIR:${PROJECT_NAME}>/imgs"
    COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_SOURCE_DIR}/img_cache" "$<TARGET_FILE_DIR:${PROJECT_NAME}>/img_cache"
    COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_SOURCE_DIR}/levels" "$<TARGET_FILE_DIR:${PROJECT_NAME}>/levels"
    COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_SOURCE_DIR}/config" "$<TARGET_FILE_DIR:${PROJECT_NAME}>/config"
)
# Link to the actual SDL3 library.
target_link_libraries(mario PRIVATE SDL3_image::SDL3_image SDL3::SDL3)##