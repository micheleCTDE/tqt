
include_directories(
  ${CMAKE_BINARY_DIR}
  ${CMAKE_CURRENT_BINARY_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_SOURCE_DIR}/mkspecs/linux-g++-64
  ${CMAKE_BINARY_DIR}/include
  ${ZLIB_INCLUDE_DIRS}
)

link_directories()


##### tt2 (executable)

set( target tt2 )

tde_add_executable( ${target}
  SOURCES
    arrowpad.cpp
    main.cpp
    mainwindow.cpp

  LINK
    tqt-mt-shared
)

tqt_automoc( ${target} )
