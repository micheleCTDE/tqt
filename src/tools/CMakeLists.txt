include_directories(
  ${CMAKE_BINARY_DIR}
  ${CMAKE_CURRENT_BINARY_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${TQT_PLATFORM_INCLUDE_DIRS}
  ${CMAKE_BINARY_DIR}/include
  ${ZLIB_INCLUDE_DIRS}
)

link_directories()


##### tools (static)

set( target tools )
set( _SRC_ tqdir_unix.cpp
           tqfile_unix.cpp
           tqfileinfo_unix.cpp
           tqmutex_unix.cpp
           tqthreadstorage_unix.cpp
           tqwaitcondition_unix.cpp
           tqlibrary_unix.cpp
           tqbitarray.cpp
           tqbuffer.cpp
           tqchar.cpp
           tqcomponentfactory.cpp
           tqcomlibrary.cpp
           tqcstring.cpp
           tqdatastream.cpp
           tqdatetime.cpp
           tqdeepcopy.cpp
           tqdir.cpp
           tqfile.cpp
           tqfileinfo.cpp
           tqgarray.cpp
           tqgcache.cpp
           tqgdict.cpp
           tqglist.cpp
           tqglobal.cpp
           tqgpluginmanager.cpp
           tqgvector.cpp
           tqiodevice.cpp
           tqlibrary.cpp
           tqlocale.cpp
           tqmap.cpp
           tqmutexpool.cpp
           tqptrcollection.cpp
           tqregexp.cpp
           tqstring.cpp
           tqsemaphore.cpp
           tqsettings.cpp
           tqstringlist.cpp
           tqtextstream.cpp
           tqunicodetables.cpp
           tqucom.cpp
           tquuid.cpp
           ${CMAKE_CURRENT_BINARY_DIR}/tqconfig.cpp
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
