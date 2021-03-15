add_subdirectory( mac )
add_subdirectory( unix )
add_subdirectory( win32 )

include_directories(
  ${CMAKE_BINARY_DIR}
  ${CMAKE_CURRENT_BINARY_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_SOURCE_DIR}/qmake
  ${CMAKE_SOURCE_DIR}/qmake/generators/unix
  ${CMAKE_SOURCE_DIR}/qmake/generators/win32
  ${CMAKE_SOURCE_DIR}/qmake/generators/mac
  ${CMAKE_BINARY_DIR}/include
)

link_directories()


##### generators (static)

set( target generators )
set( _SRC_ makefile.cpp projectgenerator.cpp)

tde_add_library( ${target} STATIC_PIC

  SOURCES
        ${_SRC_}

  DEPENDENCIES
        mac-generator-static
        unix-generator-static
        win32-generator-static

  DEPENDENCIES
    tqt-includes
)
