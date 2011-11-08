#include <qapplication.h>

#include "startup.h"

int main( int argc, char **argv )
{
    TQApplication a( argc, argv );
    StartUp s;
    TQObject::connect( &a, SIGNAL(lastWindowClosed()), &a, SLOT(tquit()) );
    return a.exec();
}
