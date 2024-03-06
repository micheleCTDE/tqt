include_directories(
  ${CMAKE_CURRENT_BINARY_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_SOURCE_DIR}/mkspecs/linux-g++-64
  ${CMAKE_BINARY_DIR}/include
)

##### tqtconfig (executable)

set( target tqtconfig )

set( ${target}_SOURCES
  colorbutton.cpp main.cpp previewframe.cpp previewwidget.cpp mainwindow.cpp
  paletteeditoradvanced.cpp
  
  mainwindowbase.ui paletteeditoradvancedbase.ui previewwidgetbase.ui
)

tde_add_executable( ${target}
  SOURCES ${${target}_SOURCES}
  LINK tqt-mt-shared
  DESTINATION ${BIN_INSTALL_DIR}
  DEPENDENCIES tquic
)
tqt_automoc( ${target} )

tde_create_translated_desktop(
  SOURCE ${target}.desktop
  DESTINATION ${QT_INSTALL_SHARE}/applications
)

install(
  FILES images/appicon.png
  DESTINATION ${QT_INSTALL_SHARE}/pixmaps
  RENAME ${target}.png
)
