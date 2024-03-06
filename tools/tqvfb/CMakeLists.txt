include_directories(
  ${CMAKE_CURRENT_BINARY_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_SOURCE_DIR}/mkspecs/linux-g++-64
  ${CMAKE_BINARY_DIR}/include
  ${PNG_INCLUDE_DIRS}
)

##### tqvfb (executable)

set( target tqvfb )

set( ${target}_SOURCES
  tqvfb.cpp tqvfbview.cpp tqvfbratedlg.cpp main.cpp qanimationwriter.cpp skin.cpp
  
  config.ui
)

tde_add_executable( ${target}
  SOURCES ${${target}_SOURCES}
  LINK tqt-mt-shared ${PNG_LIBRARIES}
  DESTINATION ${BIN_INSTALL_DIR}
  DEPENDENCIES tquic
)
tqt_automoc( ${target} INCLUDES gammaview.h AUTO )
tqt_uic_embed( ${target} FILES images/logo.png )
