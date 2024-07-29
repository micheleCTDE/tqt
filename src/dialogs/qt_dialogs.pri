# TQt dialogs module

dialogs {
	DIALOGS_P	= dialogs

	HEADERS	+= $$DIALOGS_H/tqcolordialog.h \
		  $$DIALOGS_H/tqdialog.h \
		  $$DIALOGS_H/ntqerrormessage.h \
		  $$DIALOGS_H/tqfiledialog.h \
		  $$DIALOGS_H/tqfontdialog.h \
		  $$DIALOGS_H/ntqmessagebox.h \
		  $$DIALOGS_H/ntqprogressdialog.h \
		  $$DIALOGS_H/ntqtabdialog.h \
		  $$DIALOGS_H/ntqwizard.h \
		  $$DIALOGS_H/ntqinputdialog.h

        !embedded:mac:SOURCES  += $$DIALOGS_CPP/tqfiledialog_mac.cpp $$DIALOGS_CPP/tqcolordialog_mac.cpp
	win32:SOURCES += $$DIALOGS_CPP/tqfiledialog_win.cpp
	unix:SOURCES += $$DIALOGS_CPP/qprintdialog.cpp
	unix:HEADERS   += $$DIALOGS_H/ntqprintdialog.h 

	SOURCES += $$DIALOGS_CPP/tqcolordialog.cpp \
		  $$DIALOGS_CPP/tqdialog.cpp \
		  $$DIALOGS_CPP/qerrormessage.cpp \
		  $$DIALOGS_CPP/tqfiledialog.cpp \
		  $$DIALOGS_CPP/tqfontdialog.cpp \
		  $$DIALOGS_CPP/qmessagebox.cpp \
		  $$DIALOGS_CPP/qprogressdialog.cpp \
		  $$DIALOGS_CPP/qtabdialog.cpp \
		  $$DIALOGS_CPP/qwizard.cpp \
		  $$DIALOGS_CPP/qinputdialog.cpp
}
