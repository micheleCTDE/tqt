include_directories(
  ${CMAKE_BINARY_DIR}/include
)

link_directories()


##### t2 (executable)

tde_add_executable( t2

  SOURCES
        main.cpp
  LINK
     tqt-mt-shared
)

tqt_automoc( t2 )
