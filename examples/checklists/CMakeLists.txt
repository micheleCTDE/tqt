include_directories(
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_BINARY_DIR}/include
)

link_directories()


#####  checklists (executable)

tde_add_executable( checklists

  SOURCES
        main.cpp
        checklists.cpp
  LINK
     tqt-mt-shared
)

tqt_automoc( checklists )
