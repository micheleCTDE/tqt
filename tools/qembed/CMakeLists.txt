include_directories(
  ${CMAKE_BINARY_DIR}/include
)

##### tqembed (executable)

tde_add_executable( tqembed
  SOURCES qembed.cpp
  LINK tqt-mt-shared
  DESTINATION ${BIN_INSTALL_DIR}
)
