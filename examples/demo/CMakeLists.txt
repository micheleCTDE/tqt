include_directories(
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_BINARY_DIR}/include
)

link_directories()


#####  demo (executable)

tde_add_executable( demo

  SOURCES
        frame.cpp
        qthumbwheel.cpp
        display.cpp
        textdrawing/textedit.cpp
        textdrawing/helpwindow.cpp
        dnd/dnd.cpp
        dnd/styledbutton.cpp
        dnd/iconview.cpp
        dnd/listview.cpp
        i18n/i18n.cpp
        ../aclock/aclock.cpp
        main.cpp
        dnd/dndbase.ui
        graph.cpp
        qasteroids/toplevel.cpp
        qasteroids/view.cpp
        qasteroids/ledmeter.cpp
        opengl/glworkspace.cpp
        opengl/glcontrolwidget.cpp
        opengl/gltexobj.cpp
        opengl/glbox.cpp
        opengl/glgear.cpp
        opengl/gllandscape.cpp
        opengl/fbm.c
        opengl/glinfo_x11.cpp
        opengl/printpreview.ui
        opengl/gllandscapeviewer.ui
        sql/connect.ui
        sql/sqlex.ui
        widgets/widgetsbase.ui
  LINK
     tqt-mt-shared
)

tqt_automoc( demo )
