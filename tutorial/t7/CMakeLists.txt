include_directories(
  ${CMAKE_BINARY_DIR}/include
)

link_directories()


##### t7 (executable)

tde_add_executable( t7

  SOURCES
        main.cpp
        lcdrange.cpp
  LINK
     tqt-mt-shared
)

tqt_automoc( t7 )
