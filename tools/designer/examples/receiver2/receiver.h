#include <ntqobject.h>
#include <ntqdialog.h>

class Receiver : public TQObject
{
    Q_OBJECT
public:
    void setParent( TQDialog *parent );
public slots:
    void setAmount();
private:
    TQDialog *p;
};
