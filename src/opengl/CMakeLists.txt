include_directories(
  ${CMAKE_BINARY_DIR}
  ${CMAKE_CURRENT_BINARY_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_BINARY_DIR}/include
  ${CMAKE_SOURCE_DIR}/mkspecs/linux-g++-64
  ${OPENGL_INCLUDE_DIR}
  ${X11_X11_INCLUDE_PATH}
  ${X11_Xutil_INCLUDE_PATH}
  ${FREETYPE_INCLUDE_DIRS}
  ${CMAKE_SOURCE_DIR}/src/3rdparty/opentype
)

link_directories()


##### opengl (static)

set( target opengl )
set( _SRC_ qgl.cpp
           qgl_x11.cpp
           qglcolormap.cpp
)

tde_add_library( ${target} STATIC_PIC

  SOURCES
        ${_SRC_}

  LINK
     ${OPENGL_gl_LIBRARY}
     ${OPENGL_glu_LIBRARY}
     ${X11_Xmu_LIB}
     ${FREETYPE_LIBRARIES}

  DEPENDENCIES
    tqt-includes
)

tqt_automoc( ${target}-static )

list( APPEND tqtlib_embed ${target}-static )
set( tqtlib_embed ${tqtlib_embed} PARENT_SCOPE )

set_property( TARGET ${target}-static
              APPEND PROPERTY COMPILE_DEFINITIONS
              ${DLOPEN_OPENGL} ${NO_XFTFREETYPE} ${XFT2}
)
