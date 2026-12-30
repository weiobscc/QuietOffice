#include "qo/ooxml/XmlByteScanner.h"

namespace qo::ooxml {
namespace {

struct TagToken {
    enum class Type { Start, SelfClosing, End };
    Type type = Type::Start;
    QString name;
    qsizetype start = 0;
    qsizetype end = 0;
};

bool isSpace(char c)
{
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

class Tokenizer {
public:
    explicit Tokenizer(const QByteArray& xml) : m_xml(xml) {}

    bool next(TagToken& token, core::Error& error)
    {
        while (m_pos < m_xml.size()) {
            if (m_xml.at(m_pos) != '<') {
                ++m_pos;
                continue;
            }

            const qsizetype start = m_pos;
            if (m_xml.mid(start, 4) == "<!--") {
                if (!skipUntil("-->", m_pos + 4, start, QStringLiteral("comment"), error)) {
                    return false;
                }
                continue;
            }
            if (m_xml.mid(start, 9) == "<![CDATA[") {
                if (!skipUntil("]]>", m_pos + 9, start, QStringLiteral("CDATA"), error)) {
                    return false;
                }
                continue;
            }
            if (m_xml.mid(start, 2) == "<?") {
                if (!skipUntil("?>", m_pos + 2, start, QStringLiteral("processing instruction"), error)) {
                    return false;
                }
                continue;
            }
            if (m_xml.mid(start, 2) == "<!") {
                if (!skipDeclaration(error)) {
                    return false;
                }
                continue;
            }
            if (m_xml.mid(start, 2) == "</") {
                qsizetype p = start + 2;
                while (p < m_xml.size() && isSpace(m_xml.at(p))) {
                    ++p;
                }
                const qsizetype nameStart = p;
                while (p < m_xml.size() && !isSpace(m_xml.at(p)) && m_xml.at(p) != '>') {
                    ++p;
                }
                const QString name = QString::fromUtf8(m_xml.constData() + nameStart,
                                                       static_cast<qsizetype>(p - nameStart));
                while (p < m_xml.size() && isSpace(m_xml.at(p))) {
                    ++p;
                }
                if (name.isEmpty() || p >= m_xml.size() || m_xml.at(p) != '>') {
                    error.message = QStringLiteral("Malformed closing tag at byte %1").arg(start);
                    return false;
                }
                token = {TagToken::Type::End, name, start, p + 1};
                m_pos = p + 1;
                return true;
            }

            qsizetype p = start + 1;
            const qsizetype nameStart = p;
            while (p < m_xml.size() && !isSpace(m_xml.at(p)) && m_xml.at(p) != '>'
                   && m_xml.at(p) != '/') {
                ++p;
            }
            const QString name = QString::fromUtf8(m_xml.constData() + nameStart,
                                                   static_cast<qsizetype>(p - nameStart));
            if (name.isEmpty()) {
                error.message = QStringLiteral("Malformed start tag at byte %1").arg(start);
                return false;
            }

            while (p < m_xml.size()) {
                const char c = m_xml.at(p);
                if (c == '>') {
                    token = {TagToken::Type::Start, name, start, p + 1};
                    m_pos = p + 1;
                    return true;
                }
                if (c == '/' && p + 1 < m_xml.size() && m_xml.at(p + 1) == '>') {
                    token = {TagToken::Type::SelfClosing, name, start, p + 2};
                    m_pos = p + 2;
                    return true;
                }
                if (c == '"' || c == '\'') {
                    const qsizetype quoteEnd = m_xml.indexOf(c, p + 1);
                    if (quoteEnd < 0) {
                        error.message = QStringLiteral("Unterminated attribute value at byte %1").arg(p);
                        return false;
                    }
                    p = quoteEnd + 1;
                    continue;
                }
                ++p;
            }

            error.message = QStringLiteral("Unterminated start tag at byte %1").arg(start);
            return false;
        }
        return false;
    }

private:
    bool skipUntil(const QByteArray& marker, qsizetype from, qsizetype tokenStart,
                   const QString& what, core::Error& error)
    {
        const qsizetype index = m_xml.indexOf(marker, from);
        if (index < 0) {
            error.message = QStringLiteral("Unterminated %1 starting at byte %2")
                                .arg(what)
                                .arg(tokenStart);
            return false;
        }
        m_pos = index + marker.size();
        return true;
    }

    bool skipDeclaration(core::Error& error)
    {
        qsizetype p = m_pos + 2;
        int bracketDepth = 0;
        char quote = 0;
        while (p < m_xml.size()) {
            const char c = m_xml.at(p);
            if (quote != 0) {
                if (c == quote) {
                    quote = 0;
                }
            } else if (c == '"' || c == '\'') {
                quote = c;
            } else if (c == '[') {
                ++bracketDepth;
            } else if (c == ']') {
                if (bracketDepth > 0) {
                    --bracketDepth;
                }
            } else if (c == '>' && bracketDepth == 0) {
                m_pos = p + 1;
                return true;
            }
            ++p;
        }
        error.message = QStringLiteral("Unterminated markup declaration at byte %1").arg(m_pos);
        return false;
    }

    const QByteArray& m_xml;
    qsizetype m_pos = 0;
};

struct Frame {
    QString name;
    qsizetype blockIndex = -1;
};

} // namespace

bool XmlByteScanner::scanChildren(const QByteArray& xml, const QString& containerElement,
                                  QList<XmlBlockRange>& blocks, core::Error& error)
{
    blocks.clear();
    if (containerElement.isEmpty()) {
        error.message = QStringLiteral("Container element name is empty");
        return false;
    }

    Tokenizer tokenizer(xml);
    QList<Frame> stack;
    bool foundContainer = false;
    bool finished = false;
    qsizetype containerDepth = 0;

    TagToken token;
    while (tokenizer.next(token, error)) {
        if (token.type == TagToken::Type::Start) {
            int blockIndex = -1;
            if (foundContainer && stack.size() == containerDepth) {
                blockIndex = static_cast<int>(blocks.size());
                blocks.append({token.name, token.start, 0, false});
            }

            stack.append({token.name, blockIndex});
            if (!foundContainer && token.name == containerElement) {
                foundContainer = true;
                containerDepth = stack.size();
            }
        } else if (token.type == TagToken::Type::SelfClosing) {
            if (foundContainer && stack.size() == containerDepth) {
                blocks.append({token.name, token.start, token.end, true});
            }
        } else {
            if (stack.isEmpty()) {
                error.message = QStringLiteral("Unexpected closing tag </%1> at byte %2")
                                    .arg(token.name)
                                    .arg(token.start);
                return false;
            }
            const Frame frame = stack.takeLast();
            if (frame.name != token.name) {
                error.message = QStringLiteral("Mismatched closing tag </%1> for <%2> at byte %3")
                                    .arg(token.name, frame.name)
                                    .arg(token.start);
                return false;
            }
            if (frame.blockIndex >= 0) {
                blocks[static_cast<qsizetype>(frame.blockIndex)].end = token.end;
            }
            if (foundContainer && frame.name == containerElement
                && stack.size() == containerDepth - 1) {
                finished = true;
                break;
            }
        }
    }

    if (!error.isOk()) {
        return false;
    }
    if (!foundContainer) {
        error.message = QStringLiteral("Container element <%1> was not found").arg(containerElement);
        return false;
    }
    if (!finished) {
        error.message = QStringLiteral("Container element <%1> was not closed").arg(containerElement);
        return false;
    }
    return true;
}

bool XmlByteScanner::collectElementNames(const QByteArray& xml, QStringList& names,
                                         core::Error& error)
{
    names.clear();
    Tokenizer tokenizer(xml);
    QStringList stack;
    TagToken token;

    while (tokenizer.next(token, error)) {
        if (token.type == TagToken::Type::End) {
            if (stack.isEmpty()) {
                error.message = QStringLiteral("Unexpected closing tag </%1> at byte %2")
                                    .arg(token.name)
                                    .arg(token.start);
                return false;
            }
            const QString openName = stack.takeLast();
            if (openName != token.name) {
                error.message = QStringLiteral("Mismatched closing tag </%1> for <%2> at byte %3")
                                    .arg(token.name, openName)
                                    .arg(token.start);
                return false;
            }
            continue;
        }

        names.append(token.name);
        if (token.type == TagToken::Type::Start) {
            stack.append(token.name);
        }
    }

    if (!error.isOk()) {
        return false;
    }
    if (!stack.isEmpty()) {
        error.message = QStringLiteral("Unclosed element <%1>").arg(stack.constLast());
        return false;
    }
    return true;
}

} // namespace qo::ooxml
