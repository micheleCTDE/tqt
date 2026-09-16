TEMPLATE	= app
CONFIG		+= qt warn_on console release
TARGET		= xftfallback
SOURCES		= main.cpp
INCLUDEPATH	+= ../../../src/kernel ../../../src/3rdparty/opentype ../../../include
LIBS		= $$PWD/../../../lib/libtqt-mt.so $$LIBS -lfontconfig
