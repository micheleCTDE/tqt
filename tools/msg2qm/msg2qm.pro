TEMPLATE	= app
DEPENDPATH      = ../../include
CONFIG		+= console qt warn_on release
HEADERS		=
SOURCES		= msg2qm.cpp
TARGET		= msg2qm
REQUIRES=full-config nocrosscompiler

target.path = $$bins.path
INSTALLS += target
