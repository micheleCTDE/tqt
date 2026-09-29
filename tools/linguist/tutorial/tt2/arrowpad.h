/****************************************************************
**
** Definition of ArrowPad class, translation tutorial 2
**
****************************************************************/

#ifndef ARROWPAD_H
#define ARROWPAD_H

#include <tqgrid.h>

class ArrowPad : public TQGrid
{
    TQ_OBJECT
public:
    ArrowPad( TQWidget *parent = nullptr, const char *name = nullptr );

private:
    void skip();
};

#endif
