include_directories(
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_BINARY_DIR}/include
)

link_directories()


#####  application(executable)

tde_add_executable( application

  SOURCES
        main.cpp
        application.cpp
  LINK
     tqt-mt-shared
)

tqt_automoc( application )
