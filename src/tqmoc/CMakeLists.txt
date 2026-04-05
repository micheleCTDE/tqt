include_directories(
  ${CMAKE_BINARY_DIR}
  ${CMAKE_CURRENT_BINARY_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${TQT_PLATFORM_INCLUDE_DIRS}
  ${CMAKE_BINARY_DIR}/include
)

link_directories()

remove_definitions( -DTQT_THREAD_SUPPORT )

##### tqmoc-tools (static)

set( target tqmoc-tools )
set( _SRC_ ${CMAKE_SOURCE_DIR}/src/tools/tqbuffer.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqptrcollection.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqchar.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqcstring.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqdatastream.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqdatetime.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqfile.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqdir.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqfileinfo.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqgarray.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqgdict.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqglist.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqglobal.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqgvector.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqiodevice.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqregexp.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqstring.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqlocale.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqunicodetables.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqstringlist.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqtextstream.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqbitarray.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqmap.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqgcache.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqfile_unix.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqdir_unix.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqfileinfo_unix.cpp
)

tde_add_library( ${target} STATIC_PIC

  SOURCES
        ${_SRC_}

  DEPENDENCIES
    tqt-includes
)
set_property( TARGET ${target}-static
              APPEND PROPERTY COMPILE_DEFINITIONS
              QT_MOC TQT_NO_CODECS QT_LITE_UNICODE TQT_NO_COMPONENT TQT_NO_STL TQT_NO_COMPRESS
)


##### tqmoc-codecs (static)

set( target tqmoc-codecs )
set( _SRC_ ${CMAKE_SOURCE_DIR}/src/codecs/tqtextcodec.cpp
           ${CMAKE_SOURCE_DIR}/src/codecs/tqutfcodec.cpp
)

tde_add_library( ${target} STATIC_PIC

  SOURCES
        ${_SRC_}

  DEPENDENCIES
    tqt-includes
)
set_property( TARGET ${target}-static
              APPEND PROPERTY COMPILE_DEFINITIONS
              QT_MOC TQT_NO_CODECS QT_LITE_UNICODE TQT_NO_COMPONENT TQT_NO_STL TQT_NO_COMPRESS
)


##### tqmoc (executable)

set( target tqmoc )
set( _SRC_ tqmoc_yacc.cpp )

tde_add_executable( ${target}

  SOURCES
        ${_SRC_}
  LINK
     tqmoc-tools-static
     tqmoc-codecs-static

  DEPENDENCIES
     tqmoc-tools-static
     tqmoc-codecs-static

  DESTINATION ${BIN_INSTALL_DIR}
)
