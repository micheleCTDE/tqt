# TQt kernel module

kernel {
	KERNEL_P	= kernel
	HEADERS += $$KERNEL_H/ntqabstractlayout.h \
		  $$KERNEL_H/ntqaccel.h \
		  $$KERNEL_P/qucomextra_p.h \
		  $$KERNEL_H/ntqapplication.h \
		  $$KERNEL_P/qapplication_p.h \
		  $$KERNEL_H/ntqasyncimageio.h \
		  $$KERNEL_H/ntqasyncio.h \
		  $$KERNEL_H/tqbitmap.h \
		  $$KERNEL_H/tqbrush.h \
		  $$KERNEL_H/tqclipboard.h \
		  $$KERNEL_H/tqcolor.h \
		  $$KERNEL_P/tqcolor_p.h \
		  $$KERNEL_H/ntqconnection.h \
		  $$KERNEL_H/ntqcursor.h \
		  $$KERNEL_H/tqdesktopwidget.h \
		  $$KERNEL_H/tqdragobject.h \
		  $$KERNEL_H/ntqdrawutil.h \
		  $$KERNEL_H/tqdropsite.h \
		  $$KERNEL_H/tqevent.h \
		  $$KERNEL_H/tqeventloop.h \
		  $$KERNEL_P/tqeventloop_p.h \
		  $$KERNEL_P/tqeventloop_glib_p.h \
		  $$KERNEL_H/ntqfocusdata.h \
		  $$KERNEL_H/tqfont.h \
		  $$KERNEL_P/tqfontdata_p.h \
		  $$KERNEL_H/tqfontinfo.h \
		  $$KERNEL_H/tqfontmetrics.h \
		  $$KERNEL_H/tqguardedptr.h \
		  $$KERNEL_H/ntqgif.h \
		  $$KERNEL_H/tqiconset.h \
		  $$KERNEL_H/tqimage.h \
		  $$KERNEL_P/tqimageformatinterface_p.h \
		  $$KERNEL_H/tqimageformatplugin.h \
		  $$KERNEL_H/ntqkeycode.h \
		  $$KERNEL_H/ntqkeysequence.h \
		  $$KERNEL_H/tqlayout.h \
		  $$KERNEL_P/tqlayoutengine_p.h \
		  $$KERNEL_H/tqtranslator.h \
		  $$KERNEL_H/ntqmetaobject.h \
		  $$KERNEL_H/tqmime.h \
		  $$KERNEL_H/tqmovie.h \
		  $$KERNEL_H/ntqnamespace.h \
		  $$KERNEL_H/tqnetworkprotocol.h \
		  $$KERNEL_H/tqobject.h \
 		  $$KERNEL_H/tqobjectcleanuphandler.h \
		  $$KERNEL_H/tqobjectdefs.h \
		  $$KERNEL_H/tqobjectdict.h \
		  $$KERNEL_H/tqobjectlist.h \
		  $$KERNEL_H/tqpaintdevice.h \
		  $$KERNEL_H/tqpainter.h \
		  $$KERNEL_P/tqpainter_p.h \
		  $$KERNEL_H/tqpalette.h \
		  $$KERNEL_H/tqpaintdevicemetrics.h \
		  $$KERNEL_H/tqpen.h \
		  $$KERNEL_H/tqpicture.h \
		  $$KERNEL_H/tqpixmap.h \
		  $$KERNEL_H/tqpixmapcache.h \
		  $$KERNEL_H/tqpointarray.h \
		  $$KERNEL_H/tqpoint.h \
		  $$KERNEL_H/ntqpolygonscanner.h \
		  $$KERNEL_H/tqprinter.h \
		  $$KERNEL_H/tqprocess.h \
		  $$KERNEL_H/tqrect.h \
		  $$KERNEL_H/tqregion.h \
		  $$KERNEL_H/tqsessionmanager.h \
		  $$KERNEL_H/tqsignal.h \
		  $$KERNEL_H/tqsignalmapper.h \
		  $$KERNEL_H/tqsignalslotimp.h \
		  $$KERNEL_H/tqsize.h \
		  $$KERNEL_H/tqsizegrip.h \
		  $$KERNEL_H/tqsizepolicy.h \
		  $$KERNEL_H/tqsocketnotifier.h \
		  $$KERNEL_H/ntqsound.h \
		  $$KERNEL_H/tqstyle.h \
		  $$KERNEL_H/tqstylesheet.h \
		  $$KERNEL_H/tqthread.h \
		  $$KERNEL_H/tqtimer.h \
		  $$KERNEL_H/tqurl.h \
		  $$KERNEL_H/tqlocalfs.h \
		  $$KERNEL_H/tqurloperator.h \
		  $$KERNEL_H/tqurlinfo.h \
		  $$KERNEL_H/tqwidget.h \
		  $$KERNEL_H/tqwidgetintdict.h \
		  $$KERNEL_H/tqwidgetlist.h \
		  $$KERNEL_H/ntqwindowdefs.h \
		  $$KERNEL_H/tqwmatrix.h \
		  $$KERNEL_H/ntqvariant.h \
		  $$KERNEL_P/qrichtext_p.h \
		  $$KERNEL_P/qinternal_p.h \
		  $$KERNEL_H/tqgplugin.h \
		  $$KERNEL_H/tqsimplerichtext.h \
		  $$KERNEL_CPP/qscriptengine_p.h \
		  $$KERNEL_CPP/tqtextengine_p.h \
		  $$KERNEL_CPP/tqfontengine_p.h \
		  $$KERNEL_CPP/tqtextlayout_p.h

	inputmethod {
		unix:x11 {
			HEADERS += $$KERNEL_H/ntqinputcontext.h
		} else {
			HEADERS += $$KERNEL_P/qinputcontext_p.h
		}
	}

		  glibmainloop {
		  		HEADERS+=$$KERNEL_P/tqeventloop_glib_p.h
		  } 
		  
	win32:SOURCES += $$KERNEL_CPP/qapplication_win.cpp \
		  $$KERNEL_CPP/tqclipboard_win.cpp \
		  $$KERNEL_CPP/tqcolor_win.cpp \
		  $$KERNEL_CPP/qcursor_win.cpp \
		  $$KERNEL_CPP/tqdesktopwidget_win.cpp \
		  $$KERNEL_CPP/qdnd_win.cpp \
		  $$KERNEL_CPP/tqeventloop_win.cpp \
		  $$KERNEL_CPP/tqfont_win.cpp \
		  $$KERNEL_CPP/qinputcontext_win.cpp \
		  $$KERNEL_CPP/tqmime_win.cpp \
		  $$KERNEL_CPP/tqpixmap_win.cpp \
		  $$KERNEL_CPP/tqprinter_win.cpp \
		  $$KERNEL_CPP/tqprocess_win.cpp \
		  $$KERNEL_CPP/tqpaintdevice_win.cpp \
		  $$KERNEL_CPP/tqpainter_win.cpp \
		  $$KERNEL_CPP/tqregion_win.cpp \
		  $$KERNEL_CPP/qsound_win.cpp \
		  $$KERNEL_CPP/tqthread_win.cpp \
		  $$KERNEL_CPP/tqwidget_win.cpp \
		  $$KERNEL_CPP/qole_win.c \
		  $$KERNEL_CPP/tqfontengine_win.cpp

	unix:x11 {
	      SOURCES += $$KERNEL_CPP/qapplication_x11.cpp \
		          $$KERNEL_CPP/tqclipboard_x11.cpp \
			  $$KERNEL_CPP/tqcolor_x11.cpp \
			  $$KERNEL_CPP/qcursor_x11.cpp \
			  $$KERNEL_CPP/qdnd_x11.cpp \
			  $$KERNEL_CPP/tqdesktopwidget_x11.cpp \
			  $$KERNEL_CPP/tqfont_x11.cpp \
			  $$KERNEL_CPP/qinputcontext.cpp \
			  $$KERNEL_CPP/qinputcontext_x11.cpp \
			  $$KERNEL_CPP/tqmotifdnd_x11.cpp \
			  $$KERNEL_CPP/tqpixmap_x11.cpp \
			  $$KERNEL_CPP/tqpaintdevice_x11.cpp \
			  $$KERNEL_CPP/tqpainter_x11.cpp \
			  $$KERNEL_CPP/tqregion_x11.cpp \
			  $$KERNEL_CPP/qsound_x11.cpp \
			  $$KERNEL_CPP/tqwidget_x11.cpp \
			  $$KERNEL_CPP/tqwidgetcreate_x11.cpp \
		          $$KERNEL_CPP/tqfontengine_x11.cpp
             glibmainloop {
                  SOURCES += $$KERNEL_CPP/tqeventloop_x11_glib.cpp
             } else {
                  SOURCES += $$KERNEL_CPP/tqeventloop_x11.cpp
             }

	}

	!x11:mac {
	    exists(qsound_mac.cpp):SOURCES += $$KERNEL_CPP/qsound_mac.cpp
	}
        !embedded:!x11:mac {
	      SOURCES += $$KERNEL_CPP/qapplication_mac.cpp \
		          $$KERNEL_CPP/tqclipboard_mac.cpp \
			  $$KERNEL_CPP/tqcolor_mac.cpp \
			  $$KERNEL_CPP/qcursor_mac.cpp \
			  $$KERNEL_CPP/tqmime_mac.cpp \
			  $$KERNEL_CPP/qdnd_mac.cpp \
			  $$KERNEL_CPP/tqdesktopwidget_mac.cpp \
			  $$KERNEL_CPP/tqpixmap_mac.cpp \
			  $$KERNEL_CPP/tqprinter_mac.cpp \
			  $$KERNEL_CPP/tqpaintdevice_mac.cpp \
			  $$KERNEL_CPP/tqpainter_mac.cpp \
			  $$KERNEL_CPP/tqregion_mac.cpp \
			  $$KERNEL_CPP/tqwidget_mac.cpp \
			  $$KERNEL_CPP/tqeventloop_mac.cpp \
			  $$KERNEL_CPP/tqfont_mac.cpp \
			  $$KERNEL_CPP/tqfontengine_mac.cpp
             DEFINES += QMAC_ONE_PIXEL_LOCK
        } else:unix {
	   SOURCES += $$KERNEL_CPP/tqprinter_unix.cpp \
	              $$KERNEL_CPP/qpsprinter.cpp
           glibmainloop {
              SOURCES += $$KERNEL_CPP/tqeventloop_unix_glib.cpp
           } else {
	      SOURCES += $$KERNEL_CPP/tqeventloop_unix.cpp
           }

        }
	unix:SOURCES += $$KERNEL_CPP/tqprocess_unix.cpp \
		        $$KERNEL_CPP/tqthread_unix.cpp

	SOURCES += $$KERNEL_CPP/qabstractlayout.cpp \
		  $$KERNEL_CPP/qucomextra.cpp \
		  $$KERNEL_CPP/qaccel.cpp \
		  $$KERNEL_CPP/qapplication.cpp \
		  $$KERNEL_CPP/qasyncimageio.cpp \
		  $$KERNEL_CPP/qasyncio.cpp \
		  $$KERNEL_CPP/tqbitmap.cpp \
		  $$KERNEL_CPP/tqclipboard.cpp \
		  $$KERNEL_CPP/tqcolor.cpp \
		  $$KERNEL_CPP/tqcolor_p.cpp \
		  $$KERNEL_CPP/qconnection.cpp \
		  $$KERNEL_CPP/qcursor.cpp \
		  $$KERNEL_CPP/tqdragobject.cpp \
		  $$KERNEL_CPP/qdrawutil.cpp \
		  $$KERNEL_CPP/tqdropsite.cpp \
		  $$KERNEL_CPP/tqevent.cpp \
		  $$KERNEL_CPP/tqeventloop.cpp \
		  $$KERNEL_CPP/qfocusdata.cpp \
		  $$KERNEL_CPP/tqfont.cpp \
		  $$KERNEL_CPP/tqfontdatabase.cpp \
		  $$KERNEL_CPP/tqguardedptr.cpp \
		  $$KERNEL_CPP/tqiconset.cpp \
		  $$KERNEL_CPP/tqimage.cpp \
		  $$KERNEL_CPP/tqimageformatplugin.cpp \
		  $$KERNEL_CPP/qkeysequence.cpp \
		  $$KERNEL_CPP/tqlayout.cpp \
		  $$KERNEL_CPP/tqlayoutengine.cpp \
		  $$KERNEL_CPP/tqtranslator.cpp \
		  $$KERNEL_CPP/qmetaobject.cpp \
		  $$KERNEL_CPP/tqmime.cpp \
		  $$KERNEL_CPP/tqmovie.cpp \
		  $$KERNEL_CPP/tqnetworkprotocol.cpp \
		  $$KERNEL_CPP/tqobject.cpp \
		  $$KERNEL_CPP/tqobjectcleanuphandler.cpp \
		  $$KERNEL_CPP/tqpainter.cpp \
		  $$KERNEL_CPP/tqpalette.cpp \
		  $$KERNEL_CPP/tqpaintdevicemetrics.cpp \
		  $$KERNEL_CPP/tqpicture.cpp \
		  $$KERNEL_CPP/tqpixmap.cpp \
		  $$KERNEL_CPP/tqpixmapcache.cpp \
		  $$KERNEL_CPP/tqpointarray.cpp \
		  $$KERNEL_CPP/tqpoint.cpp \
		  $$KERNEL_CPP/qpolygonscanner.cpp \
		  $$KERNEL_CPP/tqprinter.cpp \
		  $$KERNEL_CPP/tqprocess.cpp \
		  $$KERNEL_CPP/tqrect.cpp \
		  $$KERNEL_CPP/tqregion.cpp \
		  $$KERNEL_CPP/tqsignal.cpp \
		  $$KERNEL_CPP/tqsignalmapper.cpp \
		  $$KERNEL_CPP/tqsize.cpp \
		  $$KERNEL_CPP/tqsizegrip.cpp \
		  $$KERNEL_CPP/tqstyle.cpp \
		  $$KERNEL_CPP/tqsocketnotifier.cpp \
		  $$KERNEL_CPP/qsound.cpp \
		  $$KERNEL_CPP/tqstylesheet.cpp \
		  $$KERNEL_CPP/tqthread.cpp \
		  $$KERNEL_CPP/tqtimer.cpp \
		  $$KERNEL_CPP/tqurl.cpp \
		  $$KERNEL_CPP/tqlocalfs.cpp \
		  $$KERNEL_CPP/tqurloperator.cpp \
		  $$KERNEL_CPP/tqurlinfo.cpp \
		  $$KERNEL_CPP/tqwidget.cpp \
		  $$KERNEL_CPP/tqwmatrix.cpp \
		  $$KERNEL_CPP/qvariant.cpp \
		  $$KERNEL_CPP/qrichtext.cpp \
		  $$KERNEL_CPP/qinternal.cpp \
		  $$KERNEL_CPP/qrichtext_p.cpp \
		  $$KERNEL_CPP/tqgplugin.cpp \
		  $$KERNEL_CPP/tqsimplerichtext.cpp \
		  $$KERNEL_CPP/qscriptengine.cpp \
		  $$KERNEL_CPP/tqtextlayout.cpp \
		  $$KERNEL_CPP/tqtextengine.cpp

	unix:HEADERS   += $$KERNEL_P/qpsprinter_p.h \
			  $$KERNEL_H/tqfontdatabase.h

	accessibility {
	      HEADERS += $$KERNEL_H/ntqaccessible.h
	      SOURCES += $$KERNEL_CPP/qaccessible.cpp

	      !embedded:!x11:mac:SOURCES += $$KERNEL_CPP/qaccessible_mac.cpp
	      else:win32:SOURCES += $$KERNEL_CPP/qaccessible_win.cpp
	}
}
