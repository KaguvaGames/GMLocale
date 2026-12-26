cmake_minimum_required(VERSION 3.18)

# =============================================================================
# third_party: SheenBidi 3.1.0 (Apache-2.0), the Unicode Bidirectional Algorithm.
#  - One C file (gmlc_sheenbidi.c) that builds SheenBidi as a unity build with every function static: on iOS all extensions are
#    linked into one program, and GMHarfBuzz and GMTextInput carry their own SheenBidi. GMLocale reaches it only through gmlc_sb_*.
#  - An OBJECT library whose objects go straight into our library (EXT_MAIN_TARGET): static libraries (iOS) do not absorb the static
#    libraries they link.
# =============================================================================

enable_language(C) # extgen's project() enables only C++: without this, the .c files would be left out without a warning

add_library(ext_third_party INTERFACE)

set(LC_TP "${CMAKE_CURRENT_LIST_DIR}")
add_library(tp_sheenbidi OBJECT "${LC_TP}/gmlc_sheenbidi.c")
set_target_properties(tp_sheenbidi PROPERTIES POSITION_INDEPENDENT_CODE ON C_VISIBILITY_PRESET hidden C_STANDARD 99)
target_include_directories(tp_sheenbidi PRIVATE "${LC_TP}/sheenbidi/Headers" "${LC_TP}/sheenbidi/Source" "${LC_TP}")
target_compile_definitions(tp_sheenbidi PRIVATE $<$<NOT:$<CONFIG:Debug>>:NDEBUG>)
if(MSVC)
  target_compile_options(tp_sheenbidi PRIVATE /W0 /O2)
else()
  target_compile_options(tp_sheenbidi PRIVATE -w -O2 "-ffile-prefix-map=${CMAKE_SOURCE_DIR}=.")
endif()

if(NOT EXT_MAIN_TARGET)
  set(EXT_MAIN_TARGET "${PROJECT_NAME}")
endif()
target_sources(${EXT_MAIN_TARGET} PRIVATE $<TARGET_OBJECTS:tp_sheenbidi>)
# SYSTEM: our strict build must not see warnings from the headers
target_include_directories(ext_third_party SYSTEM INTERFACE "${LC_TP}")
if(UNIX AND NOT APPLE AND NOT ANDROID)
  target_link_libraries(ext_third_party INTERFACE dl)
endif()
if(ANDROID)
  target_link_libraries(ext_third_party INTERFACE dl)
endif()
if(APPLE)
  target_link_libraries(ext_third_party INTERFACE "-framework Foundation")
endif()
