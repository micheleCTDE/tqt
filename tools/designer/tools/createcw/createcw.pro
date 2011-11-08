TEMPLATE	= app
CONFIG		+= qt warn_on release
HEADERS		=
SOURCES		= main.cpp
TARGET		= createcw

target.path = $$bins.path
INSTALLS += target
