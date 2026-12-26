set(SRC_DIR ${CMAKE_CURRENT_LIST_DIR})

# GameMaker iOS integration (optional)
set(EXT_GM_XCODEPROJ_OVERRIDE "/ABS/PATH/TO/GAME.xcodeproj" CACHE STRING "" FORCE)
set(EXT_GM_APP_TARGET_OVERRIDE "" CACHE STRING "" FORCE)

# Public headers of the iOS xcframework
set(EXT_PUBLIC_HEADERS_IOS
    "${CMAKE_SOURCE_DIR}/src/ios/${PROJECT_NAME}_ios.h;${CMAKE_SOURCE_DIR}/code_gen/ios/${PROJECT_NAME}Internal_ios.h"
    CACHE STRING "Semicolon-separated list of public headers to embed in the iOS xcframework")
set(EXT_PUBLIC_HEADERS_TVOS "" CACHE STRING "Semicolon-separated list of public headers to embed in the tvOS xcframework")

# One implementation on every platform: the core, the functions, and the system side (each platform file compiles only where it
# belongs: ICU on Windows / Linux / Android, Foundation on Apple platforms). iOS adds its Objective-C++ entry points.
file(GLOB TARGET_SRCS CONFIGURE_DEPENDS "${SRC_DIR}/native/*.cpp" "${SRC_DIR}/core/*.cpp" "${SRC_DIR}/platform/*.cpp")
if(APPLE)
  list(APPEND TARGET_SRCS "${SRC_DIR}/platform/lc_sys_apple.mm")
  set_source_files_properties("${SRC_DIR}/platform/lc_sys_apple.mm" PROPERTIES COMPILE_FLAGS "-fobjc-arc")
endif()
if(EXTGEN_IS_IOS)
  file(GLOB _IOS_SRCS CONFIGURE_DEPENDS "${SRC_DIR}/ios/*.mm")
  list(APPEND TARGET_SRCS ${_IOS_SRCS})
endif()
target_sources(${PROJECT_NAME} PRIVATE ${TARGET_SRCS})
target_include_directories(${PROJECT_NAME} PRIVATE "${SRC_DIR}" "${SRC_DIR}/native" "${SRC_DIR}/core" "${SRC_DIR}/platform"
                                                   "${CMAKE_SOURCE_DIR}/third_party")
if(APPLE)
  target_link_libraries(${PROJECT_NAME} PRIVATE "-framework Foundation")
endif()
if(UNIX AND NOT APPLE)
  target_link_libraries(${PROJECT_NAME} PRIVATE dl)
endif()
# No path of the machine that built it inside the compiled files
if(MSVC)
  target_link_options(${PROJECT_NAME} PRIVATE "/PDBALTPATH:%_PDB%")
  target_compile_options(${PROJECT_NAME} PRIVATE /utf-8 /bigobj)
else()
  target_compile_options(${PROJECT_NAME} PRIVATE "-ffile-prefix-map=${CMAKE_SOURCE_DIR}=.")
endif()

# Android 15+ devices with 16 KB memory pages (required by Google Play)
if(ANDROID)
  target_link_options(${PROJECT_NAME} PRIVATE "-Wl,-z,max-page-size=16384")
endif()
