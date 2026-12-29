#ifndef EXTRACTPROGRESS_H
#define EXTRACTPROGRESS_H

#include <QString>
#include <QtGlobal>

#include <functional>

using ExtractProgressCallback = std::function<void(int current, int total, const QString &currentFile)>;
using ExtractByteProgressCallback = std::function<void(const QString &currentFile,
                                                       qint64 bytesWritten,
                                                       qint64 bytesTotal)>;

#endif
