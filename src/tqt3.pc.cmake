prefix=@CMAKE_INSTALL_PREFIX@
exec_prefix=@PC_EXEC_PREFIX@
libdir=@QT_INSTALL_LIBS@
includedir=@QT_INSTALL_HEADERS@
pluginsdir=@QT_INSTALL_PLUGINS@

Name: @PROJECT_NAME@
Description: @PROJECT_NAME@ is a multiplatform C++ GUI application framework.
Version: 3.5

Libs: -L${libdir} -ltqt-mt
Cflags: -I${includedir}
