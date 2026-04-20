include_directories(
  ${CMAKE_BINARY_DIR}/include
)

link_directories()


##### t4 (executable)

tde_add_executable( t4

  SOURCES
        main.cpp
  LINK
     tqt-mt-lib
)

tqt_automoc( t4 )
