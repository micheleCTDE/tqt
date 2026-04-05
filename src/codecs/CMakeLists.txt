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
set( _SRC_ tqbig5codec.cpp
           tqeucjpcodec.cpp
           tqeuckrcodec.cpp
           tqisciicodec.cpp
           tqgb18030codec.cpp
           tqjiscodec.cpp
           tqjpunicode.cpp
           tqhebrewcodec.cpp
           tqsjiscodec.cpp
           tqtextcodec.cpp
           tqtsciicodec.cpp
           tqutfcodec.cpp
           tqtextcodecfactory.cpp
           tqtextcodecplugin.cpp
           tqfontcncodec.cpp
           tqfonthkcodec.cpp
           tqfontjpcodec.cpp
           tqfontkrcodec.cpp
           tqfontlaocodec.cpp
           tqfonttwcodec.cpp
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
