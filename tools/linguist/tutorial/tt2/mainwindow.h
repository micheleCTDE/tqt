/****************************************************************
**
** Definition of MainWindow class, translation tutorial 2
**
****************************************************************/

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <tqmainwindow.h>

class MainWindow : public TQMainWindow
{
    TQ_OBJECT
public:
    MainWindow( TQWidget *parent = nullptr, const char *name = nullptr );
};

#endif
