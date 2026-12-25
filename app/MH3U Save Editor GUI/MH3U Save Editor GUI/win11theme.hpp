#ifndef WIN11THEME_HPP
#define WIN11THEME_HPP

#include <QApplication>
#include <QColor>
#include <QIcon>
#include <QString>
#include <QWidget>

class QFrame;
class QLabel;
class QPushButton;
class QVBoxLayout;

// Windows 11 Fluent Design (WinUI 3) helpers for Qt Widgets.
// - Applies Segoe UI Variable typography, Fluent light/dark palettes and Win11 control styles.
// - Sets native DWM window attributes on Windows (rounded corners, immersive dark title bar,
//   caption / border / text colors) so the window chrome matches the Fluent surface.
namespace Win11
{
struct Colors
{
    QColor windowBg;
    QColor sidebarBg;
    QColor layer;
    QColor layerAlt;
    QColor cardHover;
    QColor stroke;
    QColor strokeStrong;
    QColor text;
    QColor textSecondary;
    QColor textDisabled;
    QColor accent;
    QColor accentHover;
    QColor accentPressed;
    QColor accentText;
    QColor accentSubtle;
    QColor controlBg;
    QColor controlHover;
    QColor controlPressed;
    QColor controlDisabled;
    QColor inputBg;
    QColor inputBorder;
    QColor scrollbar;
    QColor scrollbarHover;
};

struct DialogButtons
{
    QPushButton *save;
    QPushButton *cancel;
};

void installTheme(QApplication &app);
void applyTheme(QApplication &app);
void polish(QWidget *window);
bool isDarkMode();
bool isWindows11();
QString platformThemeName();
const Colors &colors();

QIcon appIcon();
QIcon navIcon(const QString &kind);

QLabel *makeTitle(const QString &text, QWidget *parent = nullptr);
QLabel *makeSectionTitle(const QString &text, QWidget *parent = nullptr);
QLabel *makeCaption(const QString &text, QWidget *parent = nullptr);
QLabel *makeFieldLabel(const QString &text, QWidget *parent = nullptr);
QLabel *makeValueLabel(const QString &text, QWidget *parent = nullptr);
QFrame *makeCard(QWidget *parent = nullptr);
QPushButton *makeButton(const QString &text, bool primary = false, QWidget *parent = nullptr);
QPushButton *makeNavButton(const QString &text, const QString &iconName, QWidget *parent = nullptr);
QPushButton *makeLinkButton(const QString &text, QWidget *parent = nullptr);

// Standard WinUI ContentDialog-style layout: title, subtitle, card content and footer buttons.
QVBoxLayout *createDialogLayout(QWidget *dialog, const QString &title, const QString &subtitle);
DialogButtons addDialogButtons(QWidget *dialog, const QString &saveText = QStringLiteral("保存"));
}

#endif // WIN11THEME_HPP
