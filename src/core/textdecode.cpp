#include "textdecode.h"
#include <QObject>
#include <QStringConverter>

TextDecodeResult decodeTextBytes(QByteArray bytes) {
    TextDecodeResult result;
    QStringConverter::Encoding codec = QStringConverter::Utf8;
    if (bytes.startsWith("\xEF\xBB\xBF")) {
        result.encoding = QStringLiteral("UTF-8 BOM");
        bytes.remove(0, 3);
    } else if (bytes.startsWith("\xFF\xFE")) {
        codec = QStringConverter::Utf16LE;
        result.encoding = QStringLiteral("UTF-16 LE");
        bytes.remove(0, 2);
    } else if (bytes.startsWith("\xFE\xFF")) {
        codec = QStringConverter::Utf16BE;
        result.encoding = QStringLiteral("UTF-16 BE");
        bytes.remove(0, 2);
    } else if (bytes.contains(char(0))) {
        result.error = QObject::tr("Binary or BOM-less UTF-16 file; opening was refused.");
        return result;
    }
    if ((codec != QStringConverter::Utf8 && bytes.size() % 2 != 0) ||
        (codec == QStringConverter::Utf8 && !bytes.isValidUtf8())) {
        result.error = QObject::tr("Truncated or invalid text encoding.");
        return result;
    }
    QStringDecoder decoder(codec,
                           QStringConverter::Flag::Stateless | QStringConverter::Flag::ConvertInitialBom);
    result.text = decoder(bytes);
    if (decoder.hasError() || result.text.contains(QChar(0)) ||
        result.text.contains(QChar::ParagraphSeparator)) {
        result.error =
            QObject::tr("Invalid encoding, NUL, or unsupported U+2029 paragraph separator. Expected UTF-8 or "
                        "BOM-tagged UTF-16.");
        return result;
    }
    return result;
}
