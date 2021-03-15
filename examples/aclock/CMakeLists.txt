include_directories(
  ${CMAKE_BINARY_DIR}/include
)

link_directories()


##### aclock (executable)

tde_add_executable( aclock

  SOURCES
        aclock.cpp
        main.cpp
  LINK
     tqt-mt-shared
)

tqt_automoc( aclock )
