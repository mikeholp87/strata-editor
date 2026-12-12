#pragma once
#include <QString>
#include <QTextDocument>

namespace Markdown {
inline QTextDocument::MarkdownFeatures safeFeatures() {
    return QTextDocument::MarkdownFeatures(QTextDocument::MarkdownDialectGitHub) |
           QTextDocument::MarkdownNoHTML;
}
inline void renderSafe(QTextDocument *document, const QString &source) {
    document->setMarkdown(source, safeFeatures());
}
} // namespace Markdown
