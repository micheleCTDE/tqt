
include_directories(
  ${CMAKE_BINARY_DIR}
  ${CMAKE_CURRENT_BINARY_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}/../designer
  ${TQT_PLATFORM_INCLUDE_DIRS}
  ${CMAKE_BINARY_DIR}/include
  ${ZLIB_INCLUDE_DIRS}
)

link_directories()


##### tqdesigner (executable)

set( target tqdesigner )

tde_add_executable( ${target}
  SOURCES main.cpp
  LINK tqt-mt-lib tqassistantclient-lib tqui-lib tqtdesignercore-lib
  DESTINATION ${BIN_INSTALL_DIR}
)

tqt_automoc( ${target} )
