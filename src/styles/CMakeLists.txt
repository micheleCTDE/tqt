include_directories(
  ${CMAKE_BINARY_DIR}
  ${CMAKE_CURRENT_BINARY_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_BINARY_DIR}/include
  ${CMAKE_SOURCE_DIR}/src/kernel
)

link_directories()


##### styles (static)

set( target styles )
set( _SRC_ tqcommonstyle.cpp
           tqstyleplugin.cpp
           tqstylefactory.cpp
)

set( _STYLE_MOTIF_SRC_     tqmotifstyle.cpp     )
set( _STYLE_WINDOWS_SRC_   tqwindowsstyle.cpp   )
set( _STYLE_CDE_SRC_       tqcdestyle.cpp       )
set( _STYLE_MOTIFPLUS_SRC_ tqmotifplusstyle.cpp )
set( _STYLE_SGI_SRC_       tqsgistyle.cpp       )
set( _STYLE_COMPACT_SRC_   tqcompactstyle.cpp   )
set( _STYLE_INTERLACE_SRC_ tqinterlacestyle.cpp )
set( _STYLE_PLATINUM_SRC_  tqplatinumstyle.cpp  )

# setup style dependencies
set( _STYLE_CDE_DEPEND_       MOTIF   )
set( _STYLE_MOTIFPLUS_DEPEND_ MOTIF   )
set( _STYLE_SGI_DEPEND_       MOTIF   )
set( _STYLE_INTERLACE_DEPEND_ WINDOWS )
set( _STYLE_PLATINUM_DEPEND_  WINDOWS )
set( _STYLE_COMPACT_DEPEND_   WINDOWS )

# styles unsupported on X11
set ( _disabled_styles
    TQT_NO_STYLE_WINDOWSXP
    TQT_NO_STYLE_AQUA
    TQT_NO_STYLE_POCKETPC
    TQT_NO_STYLE_MAC
)

# process the style options
foreach( _style MOTIF WINDOWS CDE MOTIFPLUS SGI COMPACT INTERLACE PLATINUM )

    if( WITH_STYLE_${_style} AND NOT BUILD_STYLE_PLUGIN_${_style} )
        if( DEFINED _STYLE_${_style}_DEPEND_ )
            set( _depend ${_STYLE_${_style}_DEPEND_} )
            if( NOT WITH_STYLE_${_depend} )
                tde_message_fatal( "Style ${_style} requires ${_depend} to build" )
            elseif( BUILD_STYLE_PLUGIN_${_depend} )
                tde_message_fatal(
                    "Style ${_style} is getting build into TQt, but it requires style"
                    "${_depend} which is built as module. Please specify either"
                    "-DBUILD_STYLE_PLUGIN_${_style}=ON to build ${_style} as a module or"
                    "-DBUILD_STYLE_PLUGIN_${_depend}=OFF to compile ${_depend} directly"
                    "into the TQt."
                )
            endif( )
        endif( )
        list( APPEND _SRC_ ${_STYLE_${_style}_SRC_} )
     else( )
        list( APPEND _disabled_styles "TQT_NO_STYLE_${_style}" )
    endif( )

    if( BUILD_STYLE_PLUGIN_${_style} )

        unset( _style_depend_lib )

        if( DEFINED _STYLE_${_style}_DEPEND_ )
            set( _depend ${_STYLE_${_style}_DEPEND_} )
            if( BUILD_STYLE_PLUGIN_${_depend} )
                string( TOLOWER "q${_depend}style-shared" _style_depend_lib )
             elseif( NOT WITH_STYLE_${_depend} )
                tde_message_fatal( "style ${_style} requires ${_depend} to build" )
            endif( )
        endif( )

        # Note: use SHARED instead of MODULE because the styles are getting linked into each other
        string( TOLOWER "q${_style}style" _style_lib )
        tde_add_library( ${_style_lib} SHARED
          SOURCES ${_STYLE_${_style}_SRC_}
          LINK tqt-mt-lib ${_style_depend_lib}
          DESTINATION "${QT_INSTALL_PLUGINS}/styles"
          NO_EXPORT
        )
        tqt_automoc( ${_style_lib}-shared )

    endif( )

endforeach( )

tde_add_library( ${target} STATIC_PIC

  SOURCES
        ${_SRC_}

  DEPENDENCIES
    tqt-includes
)

tqt_automoc( ${target}-static )

list( APPEND tqtlib_embed ${target}-static )
set( tqtlib_embed ${tqtlib_embed} PARENT_SCOPE )

set_property(
    TARGET ${target}-static
    APPEND PROPERTY COMPILE_DEFINITIONS ${_disabled_styles}
)
