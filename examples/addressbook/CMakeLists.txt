include_directories(
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_BINARY_DIR}/include
)

link_directories()


##### addressbook (executable)

tde_add_executable( addressbook

  SOURCES
        centralwidget.cpp
        mainwindow.cpp
        main.cpp
  LINK
     tqt-mt-shared
)

tqt_automoc( addressbook )
