CONFIG += console qt warn_on release
SOURCES = qembed.cpp
TARGET  = qembed
REQUIRES=full-config nocrosscompiler

target.path = $$bins.path
INSTALLS += target
