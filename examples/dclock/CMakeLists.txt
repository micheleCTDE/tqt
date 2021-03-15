include_directories(
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_BINARY_DIR}/include
)

link_directories()


#####  dclock (executable)

tde_add_executable( dclock

  SOURCES
        dclock.cpp
        main.cpp
  LINK
     tqt-mt-shared
)

tqt_automoc( dclock )
