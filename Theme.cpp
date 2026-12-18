#include "Theme.h"

#include <QApplication>
#include <QFont>
#include <QStyleFactory>

namespace Theme {

namespace {

Variant g_variant = Variant::Light;

}  // namespace

void setVariant(Variant v) {
    g_variant = v;
}

Variant variant() {
    return g_variant;
}

bool isDark() {
    return g_variant == Variant::Dark;
}

QColor surfaceColor() {
    return isDark() ? QColor(0x1f, 0x1f, 0x1f) : QColor(0xee, 0xf0, 0xf1);
}
QColor baseColor() {
    return isDark() ? QColor(0x25, 0x25, 0x25) : Qt::white;
}
QColor textColor() {
    return isDark() ? QColor(0xe5, 0xe5, 0xe5) : QColor(0x26, 0x26, 0x26);
}
QColor mutedColor() {
    return isDark() ? QColor(0x9a, 0x9a, 0x9a) : QColor(0x7a, 0x83, 0x8e);
}
QColor borderColor() {
    return isDark() ? QColor(0x3d, 0x3d, 0x3d) : QColor(0xd0, 0xd0, 0xd0);
}
QColor hoverColor() {
    return isDark() ? QColor(0x33, 0x33, 0x33) : QColor(0xf4, 0xf5, 0xf8);
}
QColor disabledColor() {
    return isDark() ? QColor(0x55, 0x55, 0x55) : QColor(0xa0, 0xa0, 0xa0);
}

void apply(QApplication& app) {
    if (QStyle* fusion = QStyleFactory::create(QStringLiteral("Fusion"))) app.setStyle(fusion);

    QFont font;
    font.setFamilies({QStringLiteral("Segoe UI"), QStringLiteral("Helvetica Neue"), QStringLiteral("Noto Sans"),
                      QStringLiteral("Cantarell"), QStringLiteral("DejaVu Sans")});
    font.setPixelSize(12);
    app.setFont(font);

    app.setPalette(palette());
    app.setStyleSheet(styleSheet());
}

QPalette palette() {
    if (isDark()) {
        QPalette p;
        const QColor text = textColor();
        p.setColor(QPalette::Window, surfaceColor());
        p.setColor(QPalette::WindowText, text);
        p.setColor(QPalette::Base, baseColor());
        p.setColor(QPalette::AlternateBase, QColor(0x2d, 0x2d, 0x2d));
        p.setColor(QPalette::Text, text);
        p.setColor(QPalette::Button, surfaceColor());
        p.setColor(QPalette::ButtonText, text);
        p.setColor(QPalette::ToolTipBase, QColor(0x2a, 0x2a, 0x2a));
        p.setColor(QPalette::ToolTipText, text);
        p.setColor(QPalette::PlaceholderText, QColor(0x77, 0x77, 0x77));
        p.setColor(QPalette::Highlight, kAccent);
        p.setColor(QPalette::HighlightedText, Qt::white);
        p.setColor(QPalette::Link, kAccent);

        p.setColor(QPalette::Inactive, QPalette::Highlight, kAccent);
        p.setColor(QPalette::Inactive, QPalette::HighlightedText, Qt::white);

        const QColor dim = disabledColor();
        p.setColor(QPalette::Disabled, QPalette::WindowText, dim);
        p.setColor(QPalette::Disabled, QPalette::Text, dim);
        p.setColor(QPalette::Disabled, QPalette::ButtonText, dim);
        return p;
    }

    QPalette p;
    const QColor text(0x26, 0x26, 0x26);
    p.setColor(QPalette::Window, QColor(0xee, 0xf0, 0xf1));
    p.setColor(QPalette::WindowText, text);
    p.setColor(QPalette::Base, Qt::white);
    p.setColor(QPalette::AlternateBase, QColor(0xf4, 0xf5, 0xf8));
    p.setColor(QPalette::Text, text);
    p.setColor(QPalette::Button, QColor(0xee, 0xf0, 0xf1));
    p.setColor(QPalette::ButtonText, text);
    p.setColor(QPalette::ToolTipBase, QColor(0xfb, 0xfb, 0xfb));
    p.setColor(QPalette::ToolTipText, text);
    p.setColor(QPalette::PlaceholderText, QColor(0x9b, 0x9b, 0x9b));
    p.setColor(QPalette::Highlight, kAccent);
    p.setColor(QPalette::HighlightedText, Qt::white);
    p.setColor(QPalette::Link, kAccent);

    p.setColor(QPalette::Inactive, QPalette::Highlight, kAccent);
    p.setColor(QPalette::Inactive, QPalette::HighlightedText, Qt::white);

    const QColor dim(0xa0, 0xa0, 0xa0);
    p.setColor(QPalette::Disabled, QPalette::WindowText, dim);
    p.setColor(QPalette::Disabled, QPalette::Text, dim);
    p.setColor(QPalette::Disabled, QPalette::ButtonText, dim);
    return p;
}

QString styleSheet() {
    if (isDark()) {
        return QStringLiteral(R"QSS(
QToolTip {
    background-color: #2a2a2a; color: #e5e5e5;
    border: 1px solid #3d3d3d; padding: 3px 5px;
}

QMainWindow { background: transparent; }

QMenuBar {
    background: #252525; border-bottom: 1px solid #3d3d3d; padding: 1px 4px;
}
QMenuBar::item { background: transparent; padding: 4px 10px; border-radius: 3px; color: #e5e5e5; }
QMenuBar::item:selected { background: #3d8bfd; color: #ffffff; }

QMenu { background: #2d2d2d; border: 1px solid #3d3d3d; padding: 4px 0; }
QMenu::item { padding: 5px 30px 5px 26px; color: #e5e5e5; }
QMenu::item:selected { background: #3d8bfd; color: #ffffff; }
QMenu::item:disabled { color: #6b6b6b; background: transparent; }
QMenu::separator { height: 1px; background: #3d3d3d; margin: 4px 0; }

QPushButton {
    background: #2d2d2d; border: 1px solid #3d3d3d; border-radius: 4px;
    padding: 4px 12px; color: #e5e5e5; min-width: 70px;
}
QPushButton:hover { background: #3a3a3a; border-color: #5a9ce8; }
QPushButton:pressed { background: #333333; }
QPushButton:disabled { background: #252525; color: #6b6b6b; border-color: #3d3d3d; }

QLineEdit {
    background: #1f1f1f; border: 1px solid #3d3d3d; border-radius: 4px;
    padding: 4px 8px; color: #e5e5e5;
}
QLineEdit:focus { border-color: #5a9ce8; }

QSplitter::handle { background: #3d3d3d; }

QScrollBar:vertical {
    background: transparent; width: 10px; margin: 4px 2px 4px 0px; border: none;
}
QScrollBar::handle:vertical {
    background: rgba(200, 200, 200, 0.25); min-height: 32px; border-radius: 3px;
}
QScrollBar::handle:vertical:hover { background: rgba(200, 200, 200, 0.45); }
QScrollBar::handle:vertical:pressed { background: #2b88d8; }
QScrollBar:horizontal {
    background: transparent; height: 10px; margin: 0px 4px 2px 4px; border: none;
}
QScrollBar::handle:horizontal {
    background: rgba(200, 200, 200, 0.25); min-width: 32px; border-radius: 3px;
}
QScrollBar::handle:horizontal:hover { background: rgba(200, 200, 200, 0.45); }
QScrollBar::handle:horizontal:pressed { background: #2b88d8; }
QScrollBar::add-line, QScrollBar::sub-line { width: 0px; height: 0px; background: none; border: none; }
QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical,
QScrollBar::add-page:horizontal, QScrollBar::sub-page:horizontal,
QAbstractScrollArea::corner { background: transparent; }
)QSS");
    }

    return QStringLiteral(R"QSS(
QToolTip {
    background-color: #fbfbfb; color: #262626;
    border: 1px solid #d3d3d3; padding: 3px 5px;
}

QMainWindow { background: transparent; }

QMenuBar {
    background: #eef0f1; border-bottom: 1px solid #dedede; padding: 1px 4px;
}
QMenuBar::item { background: transparent; padding: 4px 10px; border-radius: 3px; color: #262626; }
QMenuBar::item:selected { background: #3d8bfd; color: #ffffff; }

QMenu { background: #eef0f1; border: 1px solid #d2d2d2; padding: 4px 0; }
QMenu::item { padding: 5px 30px 5px 26px; color: #262626; }
QMenu::item:selected { background: #3d8bfd; color: #ffffff; }
QMenu::item:disabled { color: #a3a3a3; background: transparent; }
QMenu::separator { height: 1px; background: #e4e4e4; margin: 4px 0; }

QPushButton {
    background: #ffffff; border: 1px solid #cfd4da; border-radius: 4px;
    padding: 4px 12px; color: #2b2b2b; min-width: 70px;
}
QPushButton:hover { background: #f2f6fd; border-color: #a9c4ef; }
QPushButton:pressed { background: #e6eefb; }
QPushButton:disabled { background: #f7f8fa; color: #a3a3a3; border-color: #d0d0d0; }

QLineEdit {
    background: #ffffff; border: 1px solid #cfcfcf; border-radius: 11px;
    padding: 2px 6px 2px 2px; min-height: 18px;
}
QLineEdit:focus { border: 1px solid #8ab8f8; }

QSplitter::handle { background: #d2d6dc; }

QScrollBar:vertical {
    background: transparent; width: 10px; margin: 4px 2px 4px 0px; border: none;
}
QScrollBar::handle:vertical {
    background: rgba(60, 68, 78, 0.25); min-height: 32px; border-radius: 3px;
}
QScrollBar::handle:vertical:hover { background: rgba(60, 68, 78, 0.45); }
QScrollBar::handle:vertical:pressed { background: #2b88d8; }
QScrollBar:horizontal {
    background: transparent; height: 10px; margin: 0px 4px 2px 4px; border: none;
}
QScrollBar::handle:horizontal {
    background: rgba(60, 68, 78, 0.25); min-width: 32px; border-radius: 3px;
}
QScrollBar::handle:horizontal:hover { background: rgba(60, 68, 78, 0.45); }
QScrollBar::handle:horizontal:pressed { background: #2b88d8; }
QScrollBar::add-line, QScrollBar::sub-line { width: 0px; height: 0px; background: none; border: none; }
QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical,
QScrollBar::add-page:horizontal, QScrollBar::sub-page:horizontal,
QAbstractScrollArea::corner { background: transparent; }
)QSS");
}

}  // namespace Theme
