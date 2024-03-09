include_directories(
  ${CMAKE_BINARY_DIR}/include
)

##### msg2tqm (executable)

set( target msg2tqm )

tde_add_executable( ${target}
  SOURCES ${target}.cpp
  LINK tqt-mt-shared
  DESTINATION ${BIN_INSTALL_DIR}
)
