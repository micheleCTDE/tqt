add_subdirectory( toggleaction )

include_directories(
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_BINARY_DIR}/include
)

link_directories()


##### action (executable)

tde_add_executable( action

  SOURCES
        application.cpp
        main.cpp
  LINK
     tqt-mt-shared
)

tqt_automoc( action )
