include_directories(
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_BINARY_DIR}/include
)

link_directories()


#####  cursor (executable)

tde_add_executable( cursor

  SOURCES
        cursor.cpp
  LINK
     tqt-mt-shared
)

tqt_automoc( cursor )
