cmake_minimum_required (VERSION 3.10)

if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("ActionGame")

set(RAYLIB_VERSION 6.0)
find_package(raylib ${RAYLIB_VERSION} QUIET) # QUIET or REQUIRED
if (NOT raylib_FOUND) # If there's none, fetch and build raylib
  include(FetchContent)
  FetchContent_Declare(
    raylib
    DOWNLOAD_EXTRACT_TIMESTAMP OFF
    URL https://github.com/raysan5/raylib/archive/refs/tags/${RAYLIB_VERSION}.tar.gz
  )
  FetchContent_GetProperties(raylib)
  if (NOT raylib_POPULATED) # Have we downloaded raylib yet?
    set(FETCHCONTENT_QUIET NO)
    FetchContent_MakeAvailable(raylib)
  endif()
endif()


add_executable (ActionGame 
  src/Main.cpp
  src/Input.cpp
  src/Input.h
  src/Player.h
  src/Player.cpp
  src/GlobalDef.h
  src/reasings.h
  src/ActionData.h
  src/ActionData.cpp)
target_link_libraries(${PROJECT_NAME} raylib)

target_compile_definitions(ActionGame PRIVATE
  $<$<CONFIG:Debug>:GAME_DEBUG>
)

target_include_directories(ActionGame PRIVATE src debug)

target_sources(ActionGame PRIVATE
  debug/Debug.h
)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET ActionGame PROPERTY CXX_STANDARD 20)
endif()

