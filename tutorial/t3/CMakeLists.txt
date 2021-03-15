include_directories(
  ${CMAKE_BINARY_DIR}/include
)

link_directories()


##### t3 (executable)

tde_add_executable( t3

  SOURCES
        main.cpp
  LINK
     tqt-mt-shared
)

tqt_automoc( t3 )
