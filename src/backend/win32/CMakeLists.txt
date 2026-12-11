cmake_minimum_required(VERSION 3.10)
project(perse_backend C)

set(CMAKE_C_STANDARD 99)

file(GLOB OBJECT_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/widgets/*.c"
)

add_library(perse_backend_shared SHARED win32.c utils.c ${OBJECT_SOURCES})
target_include_directories(perse_backend_shared PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
##target_include_directories(perse_backend_shared PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/widgets)

add_library(perse_backend_static STATIC win32.c utils.c ${OBJECT_SOURCES})
target_include_directories(perse_backend_static PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
##target_include_directories(perse_backend_static PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/widgets)

# Proper output names for cross-platform
set_target_properties(perse_backend_shared PROPERTIES
    OUTPUT_NAME "backend"
    PREFIX ""  # avoid libbackend.dll on Windows
	ARCHIVE_OUTPUT_NAME ""
)

set_target_properties(perse_backend_static PROPERTIES
    OUTPUT_NAME "backend"
    PREFIX ""  # avoid libbackend.a in Emscripten
)

target_link_libraries(perse_backend_shared PRIVATE comctl32)
# idk if static needs it ??

# Special case for Emscripten: don’t build shared lib
# WAIT WHY do we build for emscripten??? it doesn't the win32!!!!
if (EMSCRIPTEN)
    set_target_properties(perse_backend_shared PROPERTIES EXCLUDE_FROM_ALL TRUE)
endif()
