include_directories(
  ${CMAKE_BINARY_DIR}/include
)

link_directories()


##### t10 (executable)

tde_add_executable( t10

  SOURCES
        main.cpp
        cannon.cpp
        lcdrange.cpp
  LINK
     tqt-mt-lib
)

tqt_automoc( t10 )
