TEMPLATE	= subdirs
no-png {
    message("Tools not available without PNG support")
} else {
    SUBDIRS		= assistant/lib \
		      designer \
		      assistant \
		      linguist
    unix:SUBDIRS	+= qtconfig \
			mergetr \
			qconfig \
			makeqpf \
			msg2qm \
			qembed
}

CONFIG+=ordered
REQUIRES=full-config
