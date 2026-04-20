
include_directories(
  ${CMAKE_BINARY_DIR}
  ${CMAKE_CURRENT_BINARY_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_BINARY_DIR}/include
  ${ZLIB_INCLUDE_DIRS}
)

link_directories()


##### prepare includes

tqt_install_includes( tqassistantclient.h )


##### tqassistantclient (shared)

add_definitions( -DQT_INTERNAL_NETWORK )

tde_add_library( tqassistantclient
  SOURCES
    tqassistantclient.cpp
  LINK
    tqt-mt-lib
  VERSION 1.0.0
  DESTINATION ${LIB_INSTALL_DIR}
)

set_property(
  TARGET tqassistantclient-lib
  APPEND PROPERTY COMPILE_DEFINITIONS
    QT_INTERNAL_NETWORK
)

tqt_automoc( tqassistantclient-lib )
