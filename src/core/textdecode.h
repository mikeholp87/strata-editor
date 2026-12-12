#pragma once
#include <QByteArray>
#include <QString>

struct TextDecodeResult {
    QString text;
    QString encoding = QStringLiteral("UTF-8");
    QString error;
};

// Decode UTF-8 / BOM UTF-8 / BOM UTF-16 text. Refuses NULs, invalid encodings, and U+2029.
TextDecodeResult decodeTextBytes(QByteArray bytes);
