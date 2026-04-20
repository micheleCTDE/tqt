include_directories(
  ${CMAKE_BINARY_DIR}/include
)

link_directories()


##### t11 (executable)

tde_add_executable( t11

  SOURCES
        main.cpp
        cannon.cpp
        lcdrange.cpp
  LINK
     tqt-mt-lib
)

tqt_automoc( t11 )
