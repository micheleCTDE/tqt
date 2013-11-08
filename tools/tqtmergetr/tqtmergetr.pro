TEMPLATE	= app
CONFIG		+= console qt warn_on release
HEADERS		=
SOURCES		= tqttqtmergetr.cpp
TARGET		= tqttqtmergetr
REQUIRES=full-config nocrosscompiler

target.path = $$bins.path
INSTALLS += target
