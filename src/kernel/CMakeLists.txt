include_directories(
  ${CMAKE_BINARY_DIR}
  ${CMAKE_CURRENT_BINARY_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_BINARY_DIR}/include
  ${TQT_PLATFORM_INCLUDE_DIRS}
  ${FREETYPE_INCLUDE_DIRS}
  ${CMAKE_SOURCE_DIR}/src/3rdparty/opentype
  ${NAS_INCLUDE_DIRS}
  ${GLIB2_INCLUDE_DIRS}
  ${X11_X11_INCLUDE_PATH}
  ${X11_Xutil_INCLUDE_PATH}
  ${X11_Xft_INCLUDE_PATH}
  ${X11_Xshape_INCLUDE_PATH}
  ${X11_Xinput_INCLUDE_PATH}
  ${X11_Xinerama_INCLUDE_PATH}
  ${X11_Xrandr_INCLUDE_PATH}
  ${X11_Xrender_INCLUDE_PATH}
  ${X11_XSync_INCLUDE_PATH}
  ${X11_Xkblib_INCLUDE_PATH}
  ${X11_SM_INCLUDE_PATH}
  ${X11_Xcursor_INCLUDE_PATH}
  ${LIB_MNG_INCLUDE_DIRS}
  ${JPEG_INCLUDE_DIR}
  ${PNG_INCLUDE_DIRS}
  ${ZLIB_INCLUDE_DIRS}
)

link_directories()


##### kernel (static)

set( target kernel )
set( _SRC_ tqttdeintegration_x11.cpp
           tqapplication_x11.cpp
           tqclipboard_x11.cpp
           tqcolor_x11.cpp
           tqcursor_x11.cpp
           tqdnd_x11.cpp
           tqdesktopwidget_x11.cpp
           tqfont_x11.cpp
           tqmotifdnd_x11.cpp
           tqpixmap_x11.cpp
           tqpaintdevice_x11.cpp
           tqpainter_x11.cpp
           tqregion_x11.cpp
           tqwidget_x11.cpp
           tqwidgetcreate_x11.cpp
           tqfontengine_x11.cpp
           tqprinter_unix.cpp
           tqpsprinter.cpp
           tqprocess_unix.cpp
           tqthread_unix.cpp
           tqabstractlayout.cpp
           tqucomextra.cpp
           tqaccel.cpp
           tqapplication.cpp
           tqasyncimageio.cpp
           tqasyncio.cpp
           tqbitmap.cpp
           tqclipboard.cpp
           tqcolor.cpp
           tqcolor_p.cpp
           tqconnection.cpp
           tqcursor.cpp
           tqdragobject.cpp
           tqdrawutil.cpp
           tqdropsite.cpp
           tqevent.cpp
           tqeventloop.cpp
           tqfocusdata.cpp
           tqfont.cpp
           tqfontdatabase.cpp
           tqguardedptr.cpp
           tqiconset.cpp
           tqimage.cpp
           tqimageformatplugin.cpp
           tqkeysequence.cpp
           tqlayout.cpp
           tqlayoutengine.cpp
           tqtranslator.cpp
           tqmetaobject.cpp
           tqmime.cpp
           tqmovie.cpp
           tqnetworkprotocol.cpp
           tqobject.cpp
           tqobjectcleanuphandler.cpp
           tqpainter.cpp
           tqpalette.cpp
           tqpaintdevicemetrics.cpp
           tqpicture.cpp
           tqpixmap.cpp
           tqpixmapcache.cpp
           tqpointarray.cpp
           tqpoint.cpp
           tqpolygonscanner.cpp
           tqprinter.cpp
           tqprocess.cpp
           tqrect.cpp
           tqregion.cpp
           tqsignal.cpp
           tqsignalmapper.cpp
           tqsize.cpp
           tqsizegrip.cpp
           tqstyle.cpp
           tqsocketnotifier.cpp
           tqstylesheet.cpp
           tqthread.cpp
           tqtimer.cpp
           tqurl.cpp
           tqlocalfs.cpp
           tqurloperator.cpp
           tqurlinfo.cpp
           tqwidget.cpp
           tqwmatrix.cpp
           tqvariant.cpp
           tqrichtext.cpp
           tqinternal.cpp
           tqrichtext_p.cpp
           tqgplugin.cpp
           tqsimplerichtext.cpp
           tqscriptengine.cpp
           tqtextlayout.cpp
           tqtextengine.cpp
           tqaccessible.cpp
)

if( WITH_MODULE_INPUTMETHOD )
    list( APPEND _SRC_
        tqinputcontext.cpp
        tqinputcontext_x11.cpp
    )
endif()

if( WITH_SOUND )
    list( APPEND _SRC_ tqsound.cpp tqsound_x11.cpp )
endif()

if( WITH_GLIBMAINLOOP )
    list( APPEND _SRC_ tqeventloop_x11_glib.cpp tqeventloop_unix_glib.cpp )
 else()
    list( APPEND _SRC_ tqeventloop_x11.cpp tqeventloop_unix.cpp )
endif()

if( WITH_XFT )
    list( APPEND _SRC_ ../3rdparty/opentype/ftxopentype.c )
endif()

set( _EXTRA_HEADERS_
    tqdesktopwidget.h
    tqsessionmanager.h
)

# Setup optional image formats support
set( _PNG_libraries ${PNG_LIBRARIES} )
set( _JPEG_libraries ${JPEG_LIBRARIES} )
set( _MNG_libraries ${MNG_LIBRARIES} ${JPEG_LIBRARIES} )

unset( _img_flags )
unset( _img_libraries )

foreach( _imgfmt PNG JPEG MNG )
    if( BUILD_IMGFMT_PLUGIN_${_imgfmt} )
        string( TOLOWER "plugins/src/imageformats/${_imgfmt}/main.cpp" _plugin_main_src )
        set( _plugin_main_src ${CMAKE_SOURCE_DIR}/${_plugin_main_src} )
        string( TOLOWER "tq${_imgfmt}" _plugin_lib )
        tde_add_library( ${_plugin_lib} SHARED
          SOURCES ${_plugin_main_src}
          LINK tqt-mt-shared ${_${_imgfmt}_libraries}
          DESTINATION "${QT_INSTALL_PLUGINS}/imageformats"
        )
        tqt_automoc( ${_plugin_lib}-shared )
     elseif( WITH_IMGFMT_${_imgfmt} )
        string( TOLOWER "tq${_imgfmt}io.cpp" _imgfmt_io_src )
        list( APPEND _SRC_ ${_imgfmt_io_src} )
        list( APPEND _img_libraries ${_${_imgfmt}_libraries} )
    endif()
    if( NOT WITH_IMGFMT_${_imgfmt} OR BUILD_IMGFMT_PLUGIN_${_imgfmt} )
        list( APPEND _img_flags TQT_NO_IMAGEIO_${_imgfmt} )
    endif()
endforeach()

if( WITH_IMGFMT_GIF )
    list( APPEND _img_flags QT_BUILTIN_GIF_READER=1 )
endif()

tde_add_library( ${target} STATIC_PIC

  SOURCES
        ${_SRC_}
  LINK
     ${LIBICE_LIBRARIES}
     ${NAS_LIBRARIES}
     ${X11_X11_LIB}
     ${X11_Xft_LIB}
     ${X11_Xext_LIB}
     ${X11_Xinput_LIB}
     ${X11_Xinerama_LIB}
     ${X11_Xrandr_LIB}
     ${X11_Xrender_LIB}
     ${X11_SM_LIB}
     ${X11_Xcursor_LIB}
     ${ZLIB_LIBRARIES}
     ${LIBFONTCONFIG_LIBRARIES}
     ${GLIB2_LIBRARIES}
     ${_img_libraries}

  DEPENDENCIES
    tqt-includes
)

tqt_automoc( ${target}-static
    INCLUDES ${_EXTRA_HEADERS_} AUTO )

list( APPEND tqtlib_embed ${target}-static )
set( tqtlib_embed ${tqtlib_embed} PARENT_SCOPE )

set_property( TARGET ${target}-static
              APPEND PROPERTY COMPILE_DEFINITIONS
              ${NO_SOUND} ${NAS_SUPPORT} ${USE_GLIBMAINLOOP}
              ${NO_XFTFREETYPE} ${USE_XFT2_HEADER} ${NO_SHAPE} ${TABLET_SUPPORT}
              ${NO_XINERAMA} ${NO_XRANDR} ${NO_XRENDER} ${NO_XSYNC}
              ${NO_XKB} ${NO_SM} ${NO_XCURSOR} ${BUILTIN_GIF_READER}
              ${QT_ACCESSIBILITY_SUPPORT} ${_img_flags}
)
