include_directories(
  ${CMAKE_BINARY_DIR}
  ${CMAKE_CURRENT_BINARY_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${TQT_PLATFORM_INCLUDE_DIRS}
  ${CMAKE_BINARY_DIR}/include
)

link_directories()


##### widgets (static)

set( target widgets )
set( _SRC_ tqbuttongroup.cpp
           tqbutton.cpp
           tqdialogbuttons.cpp
           tqcheckbox.cpp
           tqcombobox.cpp
           tqwidgetresizehandler.cpp
           tqdial.cpp
           tqdockarea.cpp
           tqdockwindow.cpp
           tqframe.cpp
           tqgrid.cpp
           tqgridview.cpp
           tqgroupbox.cpp
           tqhbuttongroup.cpp
           tqheader.cpp
           tqhgroupbox.cpp
           tqhbox.cpp
           tqiconview.cpp
           tqlabel.cpp
           tqlcdnumber.cpp
           tqlineedit.cpp
           tqlistbox.cpp
           tqlistview.cpp
           tqmainwindow.cpp
           tqmenubar.cpp
           tqmenudata.cpp
           tqmultilineedit.cpp
           tqpopupmenu.cpp
           tqprogressbar.cpp
           tqpushbutton.cpp
           tqradiobutton.cpp
           tqrangecontrol.cpp
           tqscrollbar.cpp
           tqscrollview.cpp
           tqslider.cpp
           tqsplashscreen.cpp
           tqspinbox.cpp
           tqspinwidget.cpp
           tqsplitter.cpp
           tqstatusbar.cpp
           tqsyntaxhighlighter.cpp
           tqtabbar.cpp
           tqtabwidget.cpp
           tqtitlebar.cpp
           tqtoolbar.cpp
           tqtoolbox.cpp
           tqtoolbutton.cpp
           tqtooltip.cpp
           tqvalidator.cpp
           tqvbox.cpp
           tqvbuttongroup.cpp
           tqvgroupbox.cpp
           tqwhatsthis.cpp
           tqwidgetstack.cpp
           tqaction.cpp
           tqdatetimeedit.cpp
           tqeffects.cpp
           tqtextview.cpp
           tqtextbrowser.cpp
           tqtextedit.cpp
           tqwidgetplugin.cpp
)


tde_add_library( ${target} STATIC_PIC

  SOURCES
        ${_SRC_}

  DEPENDENCIES
    tqt-includes
)

tqt_automoc( ${target}-static )

list( APPEND tqtlib_embed ${target}-static )
set( tqtlib_embed ${tqtlib_embed} PARENT_SCOPE )
