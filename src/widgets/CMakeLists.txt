include_directories(
  ${CMAKE_BINARY_DIR}
  ${CMAKE_CURRENT_BINARY_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_SOURCE_DIR}/mkspecs/linux-g++-64
  ${CMAKE_BINARY_DIR}/include
)

link_directories()


##### widgets (static)

set( target widgets )
set( _SRC_ qbuttongroup.cpp
           qbutton.cpp
           qdialogbuttons.cpp
           qcheckbox.cpp
           qcombobox.cpp
           qwidgetresizehandler.cpp
           qdial.cpp
           qdockarea.cpp
           qdockwindow.cpp
           qframe.cpp
           qgrid.cpp
           qgridview.cpp
           qgroupbox.cpp
           qhbuttongroup.cpp
           qheader.cpp
           qhgroupbox.cpp
           qhbox.cpp
           qiconview.cpp
           qlabel.cpp
           qlcdnumber.cpp
           qlineedit.cpp
           qlistbox.cpp
           qlistview.cpp
           qmainwindow.cpp
           qmenubar.cpp
           qmenudata.cpp
           qmultilineedit.cpp
           qpopupmenu.cpp
           qprogressbar.cpp
           qpushbutton.cpp
           qradiobutton.cpp
           qrangecontrol.cpp
           qscrollbar.cpp
           qscrollview.cpp
           qslider.cpp
           qsplashscreen.cpp
           qspinbox.cpp
           qspinwidget.cpp
           qsplitter.cpp
           qstatusbar.cpp
           qsyntaxhighlighter.cpp
           qtabbar.cpp
           qtabwidget.cpp
           qtitlebar.cpp
           qtoolbar.cpp
           qtoolbox.cpp
           qtoolbutton.cpp
           qtooltip.cpp
           qvalidator.cpp
           qvbox.cpp
           qvbuttongroup.cpp
           qvgroupbox.cpp
           qwhatsthis.cpp
           qwidgetstack.cpp
           qaction.cpp
           qdatetimeedit.cpp
           qeffects.cpp
           qtextview.cpp
           qtextbrowser.cpp
           qtextedit.cpp
           qwidgetplugin.cpp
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
