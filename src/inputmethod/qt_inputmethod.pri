# Qt inputmetod module

inputmethod {
	INPUTMETHOD_P = inputmethod
	HEADERS +=$$INPUTMETHOD_H/qinputcontextfactory.h \
		  $$INPUTMETHOD_P/qinputcontextinterface_p.h \
		  $$INPUTMETHOD_H/qinputcontextplugin.h
	SOURCES +=$$INPUTMETHOD_CPP/qinputcontextfactory.cpp \
		  $$INPUTMETHOD_CPP/qinputcontextplugin.cpp
}
