include_directories(
  ${CMAKE_BINARY_DIR}
  ${CMAKE_CURRENT_BINARY_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_BINARY_DIR}/include
  ${TQT_PLATFORM_INCLUDE_DIRS}
  ${CMAKE_SOURCE_DIR}/src/tools
)

link_directories()


##### network (static)

set( target network )
set( _SRC_ tqdns.cpp
           tqftp.cpp
           tqhostaddress.cpp
           tqhttp.cpp
           tqnetwork.cpp
           tqserversocket.cpp
           tqsocket.cpp
           tqsocketdevice.cpp
           tqsocketdevice_unix.cpp
)

tde_add_library( ${target} STATIC_PIC

  SOURCES
        ${_SRC_}

  DEPENDENCIES
    tqt-includes
)

tqt_automoc( ${target}-static )

list( APPEND tqtlib_embed ${target}-static )
set( tqtlib_embed ${tqtlib_embed} PARENT_SCOPE )

set_property( TARGET ${target}-static
              APPEND PROPERTY COMPILE_DEFINITIONS
              ${NO_IPV6}
)
