#include "hello.h"

MyPushButton::MyPushButton( const TQString& text ) 
    : TQPushButton( text, nullptr, "mypushbutton" )
{
    tqDebug( "My PushButton has been constructed" );
}
