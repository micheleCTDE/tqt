
include_directories(
  ${CMAKE_BINARY_DIR}
  ${CMAKE_CURRENT_BINARY_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_SOURCE_DIR}/mkspecs/linux-g++-64
  ${CMAKE_BINARY_DIR}/include
  ${ZLIB_INCLUDE_DIRS}
)

link_directories()


##### tqtcreatecw (executable)

set( target tqtcreatecw )

tde_add_executable( ${target}
  SOURCES main.cpp
  LINK tqt-mt-shared
  DESTINATION ${BIN_INSTALL_DIR}
)

tqt_automoc( ${target} )
