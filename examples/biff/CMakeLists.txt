include_directories(
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_BINARY_DIR}/include
)

link_directories()


#####  biff (executable)

tde_add_executable( biff

  SOURCES
        main.cpp
        biff.cpp
  LINK
     tqt-mt-shared
)

tqt_automoc( biff )
