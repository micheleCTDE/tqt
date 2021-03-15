
include_directories(
  ${CMAKE_BINARY_DIR}
  ${CMAKE_CURRENT_BINARY_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_SOURCE_DIR}/mkspecs/linux-g++-64
  ${CMAKE_BINARY_DIR}/include
  ${ZLIB_INCLUDE_DIRS}
)

link_directories()


##### tqteditor (shared)

set( target tqteditor )

set( ${target}_SOURCES
    editor.cpp
    parenmatcher.cpp
    completion.cpp
    viewmanager.cpp
    markerwidget.cpp
    conf.cpp
    browser.cpp
    arghintwidget.cpp
    cindent.cpp
    yyindent.cpp

    preferences.ui
)

tde_add_library( ${target} SHARED
  SOURCES ${${target}_SOURCES}
  LINK tqt-mt-shared
  VERSION 1.0.0
  DESTINATION ${LIB_INSTALL_DIR}
  DEPENDENCIES tquic
)

tqt_automoc( ${target}-shared )
