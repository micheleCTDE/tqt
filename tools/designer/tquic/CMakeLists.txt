
include_directories(
  ${CMAKE_BINARY_DIR}
  ${CMAKE_CURRENT_BINARY_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}/../shared
  ${CMAKE_BINARY_DIR}/include
  ${ZLIB_INCLUDE_DIRS}
)

link_directories()


##### tquic (executable)

set( target tquic )

tde_add_executable( ${target}
  SOURCES
    main.cpp tquic.cpp form.cpp object.cpp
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
    TQUIC
)

tqt_automoc( ${target} )
