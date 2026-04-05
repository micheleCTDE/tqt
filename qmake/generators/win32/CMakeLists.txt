include_directories(
  ${CMAKE_BINARY_DIR}
  ${CMAKE_CURRENT_BINARY_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_SOURCE_DIR}/qmake
  ${CMAKE_SOURCE_DIR}/qmake/generators
  ${TQT_PLATFORM_INCLUDE_DIRS}
  ${CMAKE_BINARY_DIR}/include
)

link_directories()

remove_definitions( -DTQT_THREAD_SUPPORT )


##### tqmake-tools (static)

set( target tqmake-tools )
set( _SRC_ ${CMAKE_SOURCE_DIR}/src/tools/tqstring.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqchar.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqtextstream.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqiodevice.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqglobal.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqgdict.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqcstring.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqdatastream.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqgarray.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqbuffer.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqglist.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqptrcollection.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqfile.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqfile_unix.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqregexp.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqgvector.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqgcache.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqbitarray.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqdir.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tquuid.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqfileinfo_unix.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqdir_unix.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqfileinfo.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqdatetime.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqstringlist.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqmap.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqsettings.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqlocale.cpp
           ${CMAKE_BINARY_DIR}/src/tools/tqconfig.cpp
           ${CMAKE_SOURCE_DIR}/src/tools/tqunicodetables.cpp
)

tde_add_library( tqmake-tools STATIC_PIC

  SOURCES
        ${_SRC_}
  LINK_PRIVATE
     ${_UUID_LIBRARIES}

  DEPENDENCIES
    tqt-includes
)
set_property( TARGET ${target}-static
              APPEND PROPERTY COMPILE_DEFINITIONS
              TQT_NO_TEXTCODEC TQT_NO_UNICODETABLES TQT_NO_COMPONENT TQT_NO_STL TQT_NO_COMPRESS
)


##### win32-generator (static)

set( target win32-generator )
set( _SRC_ msvc_nmake.cpp
           winmakefile.cpp
           msvc_objectmodel.cpp
           mingw_make.cpp
           msvc_dsp.cpp
           msvc_vcproj.cpp
)

tde_add_library( ${target} STATIC_PIC

  SOURCES
        ${_SRC_}
  LINK
     ${_UUID_LIBRARIES}
     tqmake-tools-static

  DEPENDENCIES
    tqt-includes
)

#mingw_make.cpp
#msvc_dsp.cpp
#msvc_vcproj.cpp
