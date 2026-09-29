/****************************************************************
**
** TQt tutorial 1
**
****************************************************************/

#include <ntqapplication.h>
#include <ntqpushbutton.h>


int main( int argc, char **argv )
{
    TQApplication a( argc, argv );

    TQPushButton hello( "Hello world!", nullptr );
    hello.resize( 100, 30 );

    a.setMainWidget( &hello );
    hello.show();
    return a.exec();
}
