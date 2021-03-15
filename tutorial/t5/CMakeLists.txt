include_directories(
  ${CMAKE_BINARY_DIR}/include
)

link_directories()


##### t5 (executable)

tde_add_executable( t5

  SOURCES
        main.cpp
  LINK
     tqt-mt-shared
)

tqt_automoc( t5 )
