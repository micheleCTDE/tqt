include_directories(
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_BINARY_DIR}/include
)

link_directories()


#####  customlayout (executable)

tde_add_executable( customlayout

  SOURCES
        border.cpp
        card.cpp
        flow.cpp
        main.cpp
  LINK
     tqt-mt-shared
)

tqt_automoc( customlayout )
