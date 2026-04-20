include_directories(
  ${CMAKE_BINARY_DIR}/include
)

link_directories()


##### t15 (executable)

tde_add_executable( t15

  SOURCES
        main.cpp
  LINK
     tqt-mt-lib
)

tqt_automoc( t15 )
