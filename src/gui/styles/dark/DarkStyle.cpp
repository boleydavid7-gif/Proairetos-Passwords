/*
 *  Copyright (C) 2020 KeePassXC Team <team@keepassxc.org>
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, either version 2 or (at your option)
 *  version 3 of the License.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "DarkStyle.h"
#ifdef PROAIRETOS_PASSWORDS
#include "../ProairetosPalette.h"
#endif

#include <QDialog>
#include <QFile>
#include <QMainWindow>
#include <QMenuBar>
#include <QStatusBar>
#include <QToolBar>

#ifdef Q_OS_MACOS
#include "gui/osutils/OSUtils.h"
#endif

DarkStyle::DarkStyle()
    : BaseStyle()
{
#ifdef Q_OS_MACOS
    m_drawNativeMacOsToolBar = osUtils->isDarkMode();
#endif
}

QPalette DarkStyle::standardPalette() const
{
    auto palette = BaseStyle::standardPalette();
    palette.setColor(QPalette::Active, QPalette::Window, QRgb(0x3B3B3D));
    palette.setColor(QPalette::Inactive, QPalette::Window, QRgb(0x404042));
    palette.setColor(QPalette::Disabled, QPalette::Window, QRgb(0x424242));

    palette.setColor(QPalette::Active, QPalette::WindowText, QRgb(0xCACBCE));
    palette.setColor(QPalette::Inactive, QPalette::WindowText, QRgb(0xC8C8C6));
    palette.setColor(QPalette::Disabled, QPalette::WindowText, QRgb(0x707070));

    palette.setColor(QPalette::Active, QPalette::Text, QRgb(0xCACBCE));
    palette.setColor(QPalette::Inactive, QPalette::Text, QRgb(0xC8C8C6));
    palette.setColor(QPalette::Disabled, QPalette::Text, QRgb(0x707070));

    palette.setColor(QPalette::Active, QPalette::PlaceholderText, QRgb(0x7D7D82));
    palette.setColor(QPalette::Inactive, QPalette::PlaceholderText, QRgb(0x87888C));
    palette.setColor(QPalette::Disabled, QPalette::PlaceholderText, QRgb(0x737373));

    palette.setColor(QPalette::Active, QPalette::BrightText, QRgb(0x252627));
    palette.setColor(QPalette::Inactive, QPalette::BrightText, QRgb(0x2D2D2F));
    palette.setColor(QPalette::Disabled, QPalette::BrightText, QRgb(0x333333));

    palette.setColor(QPalette::Active, QPalette::Base, QRgb(0x27272A));
    palette.setColor(QPalette::Inactive, QPalette::Base, QRgb(0x2A2A2D));
    palette.setColor(QPalette::Disabled, QPalette::Base, QRgb(0x343437));

    palette.setColor(QPalette::Active, QPalette::AlternateBase, QRgb(0x2C2C30));
    palette.setColor(QPalette::Inactive, QPalette::AlternateBase, QRgb(0x2B2B2F));
    palette.setColor(QPalette::Disabled, QPalette::AlternateBase, QRgb(0x36363A));

    palette.setColor(QPalette::All, QPalette::ToolTipBase, QRgb(0x2D532D));
    palette.setColor(QPalette::All, QPalette::ToolTipText, QRgb(0xBFBFBF));

    palette.setColor(QPalette::Active, QPalette::Button, QRgb(0x28282B));
    palette.setColor(QPalette::Inactive, QPalette::Button, QRgb(0x28282B));
    palette.setColor(QPalette::Disabled, QPalette::Button, QRgb(0x2B2A2A));

    palette.setColor(QPalette::Active, QPalette::ButtonText, QRgb(0xB9B9BE));
    palette.setColor(QPalette::Inactive, QPalette::ButtonText, QRgb(0x9E9FA5));
    palette.setColor(QPalette::Disabled, QPalette::ButtonText, QRgb(0x73747E));

    palette.setColor(QPalette::Active, QPalette::Highlight, QRgb(0x2D532D));
    palette.setColor(QPalette::Inactive, QPalette::Highlight, QRgb(0x354637));
    palette.setColor(QPalette::Disabled, QPalette::Highlight, QRgb(0x293D29));

    palette.setColor(QPalette::Active, QPalette::HighlightedText, QRgb(0xCCCCCC));
    palette.setColor(QPalette::Inactive, QPalette::HighlightedText, QRgb(0xCECECE));
    palette.setColor(QPalette::Disabled, QPalette::HighlightedText, QRgb(0x707070));

    palette.setColor(QPalette::All, QPalette::Light, QRgb(0x414145));
    palette.setColor(QPalette::All, QPalette::Midlight, QRgb(0x39393C));
    palette.setColor(QPalette::All, QPalette::Mid, QRgb(0x2F2F32));
    palette.setColor(QPalette::All, QPalette::Dark, QRgb(0x202022));
    palette.setColor(QPalette::All, QPalette::Shadow, QRgb(0x19191A));

    palette.setColor(QPalette::All, QPalette::Link, QRgb(0x68B668));
    palette.setColor(QPalette::Disabled, QPalette::Link, QRgb(0x74A474));
    palette.setColor(QPalette::All, QPalette::LinkVisited, QRgb(0x75B875));
    palette.setColor(QPalette::Disabled, QPalette::LinkVisited, QRgb(0x77A677));

#ifdef PROAIRETOS_PASSWORDS
    palette.setColor(QPalette::Active, QPalette::Window, QRgb(0x172332));
    palette.setColor(QPalette::Inactive, QPalette::Window, QRgb(0x172332));
    palette.setColor(QPalette::Active, QPalette::Base, QRgb(0x101B28));
    palette.setColor(QPalette::Inactive, QPalette::Base, QRgb(0x101B28));
    palette.setColor(QPalette::Active, QPalette::AlternateBase, QRgb(0x142130));
    palette.setColor(QPalette::Inactive, QPalette::AlternateBase, QRgb(0x142130));
    palette.setColor(QPalette::Active, QPalette::Button, QRgb(0x253548));
    palette.setColor(QPalette::Inactive, QPalette::Button, QRgb(0x253548));
    palette.setColor(QPalette::Active, QPalette::Text, QRgb(0xE5EDF5));
    palette.setColor(QPalette::Inactive, QPalette::Text, QRgb(0xE5EDF5));
    palette.setColor(QPalette::Active, QPalette::WindowText, QRgb(0xE5EDF5));
    palette.setColor(QPalette::Inactive, QPalette::WindowText, QRgb(0xE5EDF5));
    palette.setColor(QPalette::Active, QPalette::Highlight, QRgb(0x286780));
    palette.setColor(QPalette::Inactive, QPalette::Highlight, QRgb(0x286780));
    palette.setColor(QPalette::Active, QPalette::HighlightedText, QRgb(0xFFFFFF));
    palette.setColor(QPalette::Inactive, QPalette::HighlightedText, QRgb(0xFFFFFF));
    palette.setColor(QPalette::Active, QPalette::Link, QRgb(0x91D6EA));
    palette.setColor(QPalette::Inactive, QPalette::Link, QRgb(0x91D6EA));
    palette.setColor(QPalette::Active, QPalette::ToolTipBase, QRgb(0x30465C));
    palette.setColor(QPalette::Inactive, QPalette::ToolTipBase, QRgb(0x30465C));
    palette.setColor(QPalette::Active, QPalette::ToolTipText, QRgb(0xF1F6FA));
    palette.setColor(QPalette::Inactive, QPalette::ToolTipText, QRgb(0xF1F6FA));
    ProairetosPalette::apply(palette, true);
#endif
    return palette;
}

QString DarkStyle::getAppStyleSheet() const
{
    QFile extStylesheetFile(QStringLiteral(":/styles/dark/darkstyle.qss"));
    if (extStylesheetFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        auto stylesheet = QString::fromUtf8(extStylesheetFile.readAll());
#ifdef PROAIRETOS_PASSWORDS
        stylesheet += QStringLiteral(R"qss(
DatabaseWidget, DatabaseWidget #groupView, DatabaseWidget #tagView {
    background: palette(window);
}
DatabaseWidget #groupView::item, DatabaseWidget #tagView::item {
    min-height: 27px; padding: 3px 6px; margin: 1px 3px; border-radius: 5px;
}
DatabaseWidget #groupView::item:selected, DatabaseWidget #tagView::item:selected {
    background: palette(highlight); color: palette(highlighted-text);
}
DatabaseWidget #groupView::item:hover:!selected, DatabaseWidget #tagView::item:hover:!selected {
    background: palette(alternate-base);
}
DatabaseWidget #entryView { background: palette(base); border: 1px solid palette(mid); border-radius: 7px; }
DatabaseWidget #entryView::item { padding: 4px; }
DatabaseWidget #previewWidget { border-top: 1px solid palette(mid); }
QToolBar#toolBar { spacing: 5px; padding: 5px; border: none; }
QToolBar#toolBar QToolButton { padding: 5px; border-radius: 5px; }
QToolBar#toolBar QToolButton:hover { background: palette(button); }
QLineEdit#searchEdit { min-height: 25px; border-radius: 6px; padding: 3px 6px; }
QPushButton:default:hover, QPushButton:checked:hover { background: palette(highlight); }
QToolTip { color: palette(tool-tip-text); background: palette(tool-tip-base); padding: 6px; }
QGroupBox::title { color: palette(link); }
DatabaseOpenWidget #centralStack {
    background: palette(base); border: 1px solid palette(mid); border-radius: 10px;
}
DatabaseOpenWidget #labelHeadline { color: palette(window-text); }
DatabaseOpenWidget #fileNameLabel { color: palette(window-text); }
DatabaseOpenWidget #centralStack QLineEdit, EditEntryWidget QLineEdit {
    min-height: 26px; border-radius: 5px; padding: 3px 6px;
}
DatabaseOpenWidget QDialogButtonBox QPushButton { min-height: 28px; min-width: 88px; }
EntryPreviewWidget #entryTitleLabel { font-weight: 600; }
EntryPreviewWidget QToolButton { padding: 4px; border-radius: 5px; }
EntryPreviewWidget QToolButton:hover { background: palette(button); }
EntryPreviewWidget QTabBar::tab { padding: 7px 12px; }
EntryPreviewWidget QTabBar::tab:selected { border-bottom: 2px solid palette(highlight); }
EditEntryWidget QComboBox { min-height: 28px; }
)qss");
#endif
        return stylesheet;
    }
    qWarning("Failed to load dark theme stylesheet.");
    return {};
}

void DarkStyle::polish(QWidget* widget)
{
    if (qobject_cast<QMainWindow*>(widget) || qobject_cast<QDialog*>(widget) || qobject_cast<QMenuBar*>(widget)
        || qobject_cast<QToolBar*>(widget)) {
        auto palette = widget->palette();
#if defined(Q_OS_MACOS)
        if (!osUtils->isDarkMode()) {
            palette.setColor(QPalette::Active, QPalette::Window, QRgb(0x2A2A2A));
            palette.setColor(QPalette::Inactive, QPalette::Window, QRgb(0x2D2D2D));
            palette.setColor(QPalette::Disabled, QPalette::Window, QRgb(0x2D2D2D));
        }
#else
        palette.setColor(QPalette::Active, QPalette::Window, QRgb(0x2F2F30));
        palette.setColor(QPalette::Inactive, QPalette::Window, QRgb(0x313133));
        palette.setColor(QPalette::Disabled, QPalette::Window, QRgb(0x3A3A3B));
#endif

#ifdef PROAIRETOS_PASSWORDS
        palette.setColor(QPalette::Active, QPalette::Window, QRgb(0x172332));
        palette.setColor(QPalette::Inactive, QPalette::Window, QRgb(0x172332));
#endif
        widget->setPalette(palette);
    }
}
