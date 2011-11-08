#ifndef TQTMD5_H
#define TQTMD5_H
#include <qstring.h>
#include <qcstring.h>

void qtMD5(const TQByteArray &src, unsigned char *digest);
TQString qtMD5(const TQByteArray &src);

#endif


