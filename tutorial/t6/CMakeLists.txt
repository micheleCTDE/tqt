include_directories(
  ${CMAKE_BINARY_DIR}/include
)

link_directories()


##### t6 (executable)

tde_add_executable( t6

  SOURCES
        main.cpp
  LINK
     tqt-mt-shared
)

tqt_automoc( t6 )
