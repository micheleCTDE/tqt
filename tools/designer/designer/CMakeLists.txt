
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


##### tqtdesignercore (shared)

set( target tqtdesignercore )

set( ${target}_SOURCES
    command.cpp
    formwindow.cpp
    defs.cpp
    layout.cpp
    mainwindow.cpp
    mainwindowactions.cpp
    metadatabase.cpp
    pixmapchooser.cpp
    propertyeditor.cpp
    resource.cpp
    sizehandle.cpp
    orderindicator.cpp
    widgetfactory.cpp
    hierarchyview.cpp
    listboxeditorimpl.cpp
    newformimpl.cpp
    workspace.cpp
    listvieweditorimpl.cpp
    customwidgeteditorimpl.cpp
    paletteeditorimpl.cpp
    styledbutton.cpp
    iconvieweditorimpl.cpp
    multilineeditorimpl.cpp
    formsettingsimpl.cpp
    asciivalidator.cpp
    designerapp.cpp
    designerappiface.cpp
    actioneditorimpl.cpp
    actionlistview.cpp
    actiondnd.cpp
    project.cpp
    projectsettingsimpl.cpp
    sourceeditor.cpp
    outputwindow.cpp
    ../shared/widgetdatabase.cpp
    ../shared/parser.cpp
    pixmapcollection.cpp
    previewframe.cpp
    previewwidgetimpl.cpp
    paletteeditoradvancedimpl.cpp
    sourcefile.cpp
    wizardeditorimpl.cpp
    qcompletionedit.cpp
    timestamp.cpp
    formfile.cpp
    widgetaction.cpp
    propertyobject.cpp
    startdialogimpl.cpp
    syntaxhighlighter_html.cpp
    connectionitems.cpp
    editfunctionsimpl.cpp
    variabledialogimpl.cpp
    listviewdnd.cpp
    listboxdnd.cpp
    listdnd.cpp
    listboxrename.cpp
    connectiontable.cpp
    popupmenueditor.cpp
    menubareditor.cpp

    listboxeditor.ui
    editfunctions.ui
    newform.ui
    listvieweditor.ui
    customwidgeteditor.ui
    paletteeditor.ui
    iconvieweditor.ui
    preferences.ui
    multilineeditor.ui
    formsettings.ui
    about.ui
    pixmapfunction.ui
    createtemplate.ui
    actioneditor.ui
    projectsettings.ui
    finddialog.ui
    replacedialog.ui
    gotolinedialog.ui
    pixmapcollectioneditor.ui
    previewwidget.ui
    paletteeditoradvanced.ui
    wizardeditor.ui
    listeditor.ui
    startdialog.ui
    richtextfontdialog.ui
    connectiondialog.ui
    variabledialog.ui
    configtoolboxdialog.ui
)

if( WITH_MODULE_SQL )
  list( APPEND ${target}_SOURCES
    database.cpp dbconnectionimpl.cpp dbconnectionsimpl.cpp
    dbconnections.ui dbconnection.ui dbconnectioneditor.ui
  )
endif()

if( WITH_MODULE_TABLE )
  list( APPEND ${target}_SOURCES
    tableeditorimpl.cpp
    tableeditor.ui
  )
endif()

file(
  GLOB ${target}_IMAGES
  RELATIVE ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}/images/*.png
)
list( SORT ${target}_IMAGES )

tde_add_library( ${target} SHARED
  SOURCES ${${target}_SOURCES}
  LINK tqt-mt-shared tqassistantclient-shared tqui-shared
  VERSION 1.0.0
  DESTINATION ${LIB_INSTALL_DIR}
  DEPENDENCIES tquic
)

set_property(
  TARGET ${target}-shared
  APPEND PROPERTY COMPILE_DEFINITIONS
    DESIGNER
    QT_INTERNAL_XML
    QT_INTERNAL_WORKSPACE
    QT_INTERNAL_TABLE
)

tqt_automoc( ${target}-shared )
tqt_uic_embed( ${target}-shared PROJECT ${target} FILES ${${target}_IMAGES} )


##### other data

tde_create_translated_desktop(
  SOURCE tqdesigner.desktop
  DESTINATION ${QT_INSTALL_SHARE}/applications
)

install(
  FILES images/designer_appicon.png
  DESTINATION ${QT_INSTALL_SHARE}/pixmaps
  RENAME tqdesigner.png
)

if( BUILD_TRANSLATIONS )
  tqt_create_translation()
endif()

file(
  GLOB templates
  RELATIVE ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}/../templates/*
)
list( SORT templates )
install(
  FILES ${templates}
  DESTINATION ${QT_INSTALL_DATA}/templates
)
