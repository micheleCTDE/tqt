/****************************************************************
**
** TQt tutorial 3
**
****************************************************************/

#include <qapplication.h>
#include <qpushbutton.h>
#include <qfont.h>
#include <qvbox.h>

int main( int argc, char **argv )
{
    TQApplication a( argc, argv );

    TQVBox box;
    box.resize( 200, 120 );

    TQPushButton tquit( "Quit", &box );
    tquit.setFont( TQFont( "Times", 18, TQFont::Bold ) );

    TQObject::connect( &tquit, SIGNAL(clicked()), &a, SLOT(tquit()) );

    a.setMainWidget( &box );
    box.show();

    return a.exec();
}
