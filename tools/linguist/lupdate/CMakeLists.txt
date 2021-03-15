
include_directories(
  ${CMAKE_BINARY_DIR}
  ${CMAKE_CURRENT_BINARY_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}/../shared
  ${CMAKE_SOURCE_DIR}/mkspecs/linux-g++-64
  ${CMAKE_BINARY_DIR}/include
  ${ZLIB_INCLUDE_DIRS}
)

link_directories()


##### tqlupdate (executable)

set( target tqlupdate )

tde_add_executable( ${target}
  SOURCES
    fetchtr.cpp
    main.cpp
    merge.cpp
    numberh.cpp
    sametexth.cpp
    ../shared/metatranslator.cpp
    ../shared/proparser.cpp

  LINK
    tqt-mt-shared

  DESTINATION ${BIN_INSTALL_DIR}
)

set_property(
  TARGET ${target}
  APPEND PROPERTY COMPILE_DEFINITIONS
    QT_INTERNAL_XML
)

tqt_automoc( ${target} )
