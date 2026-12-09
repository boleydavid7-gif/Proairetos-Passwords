#pragma once
// Appearance-only input. Never read vault data or pass credentials to the shell.
#include <cmath>
#include <QColor>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QPalette>
#include <QRegularExpression>
namespace ProairetosPalette {
inline QByteArray read()
{
    const auto root = qEnvironmentVariable("PROAIRETOS_LABWC_DIR");
    if (root.isEmpty() || !QDir::isAbsolutePath(root)) return {};
    QFile file(QDir(root).filePath("terminal-theme.json"));
    if (!file.open(QIODevice::ReadOnly) || file.size() > 16384) return {};
    const auto bytes = file.read(16385);
    return bytes.size() <= 16384 ? bytes : QByteArray{};
}
inline QJsonObject theme()
{
    return QJsonDocument::fromJson(read()).object();
}
inline QColor color(const QJsonObject& colors, const QString& key)
{
    const auto value = colors.value(key).toString();
    static const QRegularExpression hex(QStringLiteral("^#[0-9a-fA-F]{6}$"));
    return hex.match(value).hasMatch() ? QColor(value) : QColor{};
}
inline double luminance(const QColor& c)
{
    auto channel = [](double v) { return v <= 0.04045 ? v / 12.92 : std::pow((v + 0.055) / 1.055, 2.4); };
    return 0.2126 * channel(c.redF()) + 0.7152 * channel(c.greenF()) + 0.0722 * channel(c.blueF());
}
inline double contrast(const QColor& a, const QColor& b)
{
    const auto x = luminance(a), y = luminance(b);
    return (qMax(x,y)+0.05)/(qMin(x,y)+0.05);
}
inline void apply(QPalette& palette, bool dark)
{
    const auto value = theme();
    if (!value.value("dark").isBool() || value.value("dark").toBool() != dark) return;
    const auto colors = value.value("colors").toObject();
    const auto accent = color(colors, "accent");
    if (!accent.isValid()) return;
    const QColor white(Qt::white), black(Qt::black);
    const auto foreground = contrast(accent, white) >= contrast(accent, black) ? white : black;
    for (const auto group : {QPalette::Active, QPalette::Inactive}) {
        palette.setColor(group, QPalette::Highlight, accent);
        palette.setColor(group, QPalette::HighlightedText, foreground);
        if (contrast(accent, palette.color(group, QPalette::Base)) >= 4.5)
            palette.setColor(group, QPalette::Link, accent);
    }
}
}
