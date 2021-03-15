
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


##### tquic (executable)

set( target tquic )

tde_add_executable( ${target}
  SOURCES
    main.cpp uic.cpp form.cpp object.cpp
    subclassing.cpp embed.cpp
    ../shared/widgetdatabase.cpp
    ../shared/domtool.cpp
    ../shared/parser.cpp

  LINK
    tqt-mt-shared

  DESTINATION
    ${BIN_INSTALL_DIR}
)

set_property(
  TARGET ${target}
  APPEND PROPERTY COMPILE_DEFINITIONS
    QT_INTERNAL_XML
    UIC
)

tqt_automoc( ${target} )
