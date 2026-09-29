/****************************************************************
**
** Translation tutorial 1
**
****************************************************************/

#include <tqapplication.h>
#include <tqpushbutton.h>
#include <tqtranslator.h>


int main( int argc, char **argv )
{
    TQApplication app( argc, argv );

    TQTranslator translator( nullptr );
    translator.load( "tt1_la", "." );
    app.installTranslator( &translator );

    TQPushButton hello( TQPushButton::tr("Hello world!"), nullptr );

    app.setMainWidget( &hello );
    hello.show();
    return app.exec();
}
