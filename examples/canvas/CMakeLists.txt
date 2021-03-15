include_directories(
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_BINARY_DIR}/include
)

link_directories()


#####  canvas (executable)

tde_add_executable( canvas

  SOURCES
        main.cpp
        canvas.cpp
  LINK
     tqt-mt-shared
)

tqt_automoc( canvas )
