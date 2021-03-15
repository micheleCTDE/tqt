include_directories(
  ${CMAKE_BINARY_DIR}/include
)

link_directories()


##### t12 (executable)

tde_add_executable( t12

  SOURCES
        main.cpp
        cannon.cpp
        lcdrange.cpp
  LINK
     tqt-mt-shared
)

tqt_automoc( t12 )
