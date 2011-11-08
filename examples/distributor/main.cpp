#include <qapplication.h>
#include "distributor.h"

int main( int argc, char ** argv )
{
    TQApplication a( argc, argv );
    Distributor w;
    w.show();
    a.connect( &a, SIGNAL( lastWindowClosed() ), &a, SLOT( tquit() ) );
    return a.exec();
}
