include_directories(
  ${CMAKE_BINARY_DIR}/include
)

link_directories()


##### t13 (executable)

tde_add_executable( t13

  SOURCES
        main.cpp
        cannon.cpp
        gamebrd.cpp
        lcdrange.cpp
  LINK
     tqt-mt-shared
)

tqt_automoc( t13 )
