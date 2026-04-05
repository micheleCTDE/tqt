include_directories(
  ${CMAKE_BINARY_DIR}
  ${CMAKE_CURRENT_BINARY_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_BINARY_DIR}/include
  ${TQT_PLATFORM_INCLUDE_DIRS}
  ${TIRPC_INCLUDE_DIRS}
  ${FREETYPE_INCLUDE_DIRS}
  ${CUPS_INCLUDE_DIR}
)

link_directories()


##### dialogs (static)

set( target dialogs )
set( _SRC_ tqprintdialog.cpp
           tqcolordialog.cpp
           tqdialog.cpp
           tqerrormessage.cpp
           tqfiledialog.cpp
           tqfontdialog.cpp
           tqmessagebox.cpp
           tqprogressdialog.cpp
           tqtabdialog.cpp
           tqwizard.cpp
           tqinputdialog.cpp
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
              ${NO_CUPS}
)
