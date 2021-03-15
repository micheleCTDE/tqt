include_directories(
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_BINARY_DIR}/include
)

link_directories()


##### toggleaction (executable)

tde_add_executable( toggleaction

  SOURCES
        toggleaction.cpp
  LINK
     tqt-mt-shared
)

tqt_automoc( toggleaction )
