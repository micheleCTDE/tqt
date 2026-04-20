include_directories(
  ${CMAKE_BINARY_DIR}/include
)

link_directories()


##### t1 (executable)

tde_add_executable( t1

  SOURCES
        main.cpp
  LINK
     tqt-mt-lib
)

tqt_automoc( t1 )
