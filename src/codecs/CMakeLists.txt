include_directories(
  ${CMAKE_BINARY_DIR}
  ${CMAKE_CURRENT_BINARY_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${TQT_PLATFORM_INCLUDE_DIRS}
  ${CMAKE_BINARY_DIR}/include
)

link_directories()


##### codecs (static)

set( target codecs )
set( _SRC_ qbig5codec.cpp
           qeucjpcodec.cpp
           qeuckrcodec.cpp
           qisciicodec.cpp
           qgb18030codec.cpp
           qjiscodec.cpp
           qjpunicode.cpp
           qrtlcodec.cpp
           qsjiscodec.cpp
           qtextcodec.cpp
           qtsciicodec.cpp
           qutfcodec.cpp
           qtextcodecfactory.cpp
           qtextcodecplugin.cpp
           qfontcncodec.cpp
           qfonthkcodec.cpp
           qfontjpcodec.cpp
           qfontkrcodec.cpp
           qfontlaocodec.cpp
           qfonttwcodec.cpp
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
