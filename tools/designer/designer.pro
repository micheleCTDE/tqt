TEMPLATE = subdirs

CONFIG  += ordered

SUBDIRS	=  uic \
	   uilib \
	   designer \
	   app \
	   tools/tqttqtcreatecw \
	   tools/tqtqtconv2ui

dll:SUBDIRS *=  editor plugins
shared:SUBDIRS *=  editor plugins
REQUIRES=full-config nocrosscompiler
