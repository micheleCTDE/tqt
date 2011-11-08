TEMPLATE	= app
CONFIG		+= console qt warn_on release
HEADERS		=
SOURCES		= mergetr.cpp
TARGET		= mergetr
REQUIRES=full-config nocrosscompiler

target.path = $$bins.path
INSTALLS += target
