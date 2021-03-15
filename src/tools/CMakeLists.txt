include_directories(
  ${CMAKE_BINARY_DIR}
  ${CMAKE_CURRENT_BINARY_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_SOURCE_DIR}/mkspecs/linux-g++-64
  ${CMAKE_BINARY_DIR}/include
  ${ZLIB_INCLUDE_DIRS}
)

link_directories()


##### tools (static)

set( target tools )
set( _SRC_ qdir_unix.cpp
           qfile_unix.cpp
           qfileinfo_unix.cpp
           qmutex_unix.cpp
           qthreadstorage_unix.cpp
           qwaitcondition_unix.cpp
           qlibrary_unix.cpp
           qbitarray.cpp
           qbuffer.cpp
           qcomponentfactory.cpp
           qcomlibrary.cpp
           qcstring.cpp
           qdatastream.cpp
           qdatetime.cpp
           qdeepcopy.cpp
           qdir.cpp
           qfile.cpp
           qfileinfo.cpp
           qgarray.cpp
           qgcache.cpp
           qgdict.cpp
           qglist.cpp
           qglobal.cpp
           qgpluginmanager.cpp
           qgvector.cpp
           qiodevice.cpp
           qlibrary.cpp
           qlocale.cpp
           qmap.cpp
           qmutexpool.cpp
           qptrcollection.cpp
           qregexp.cpp
           qstring.cpp
           qsemaphore.cpp
           qsettings.cpp
           qstringlist.cpp
           qtextstream.cpp
           qunicodetables.cpp
           qucom.cpp
           quuid.cpp
           ${CMAKE_BINARY_DIR}/src/tools/qconfig.cpp
)

tde_add_library( ${target} STATIC_PIC

  SOURCES
        ${_SRC_}
  LINK
     ${_UUID_LIBRARIES}
     ${CMAKE_DL_LIBS}

  DEPENDENCIES
    tqt-includes
)


tqt_automoc( ${target}-static )

list( APPEND tqtlib_embed ${target}-static )
set( tqtlib_embed ${tqtlib_embed} PARENT_SCOPE )
