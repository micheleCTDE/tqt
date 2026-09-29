#include "creditformbase.h"

class CreditForm : public CreditFormBase
{
    TQ_OBJECT
public:
    CreditForm( TQWidget* parent = nullptr, const char* name = nullptr, 
		bool modal = false, WFlags fl = 0 );
    ~CreditForm();
public slots:
    void setAmount();
};
