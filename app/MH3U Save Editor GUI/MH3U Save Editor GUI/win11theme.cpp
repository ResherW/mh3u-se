#include "win11theme.hpp"
#include "version.hpp"

#include <QDir>
#include <QEvent>
#include <QFont>
#include <QFrame>
#include <QGraphicsDropShadowEffect>
#include <QGuiApplication>
#include <QHBoxLayout>
#include <QLabel>
#include <QPainter>
#include <QPainterPath>
#include <QPalette>
#include <QPixmap>
#include <QPushButton>
#include <QStyle>
#include <QStyleFactory>
#include <QStyleHints>
#include <QSysInfo>
#include <QVBoxLayout>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <dwmapi.h>
#include <shobjidl.h>
#endif

namespace
{
// Windows 11 DWM attribute ids (kept local to avoid SDK header version differences).
constexpr unsigned long kDwmwaUseImmersiveDarkModeLegacy = 19;
constexpr unsigned long kDwmwaUseImmersiveDarkMode = 20;
constexpr unsigned long kDwmwaWindowCornerPreference = 33;
constexpr unsigned long kDwmwaBorderColor = 34;
constexpr unsigned long kDwmwaCaptionColor = 35;
constexpr unsigned long kDwmwaTextColor = 36;
constexpr unsigned long kDwmwcpRound = 2;

Win11::Colors makeLightColors()
{
    Win11::Colors c;
    c.windowBg = QColor(QStringLiteral("#F3F3F3"));
    c.sidebarBg = QColor(QStringLiteral("#F7F7F7"));
    c.layer = QColor(QStringLiteral("#FFFFFF"));
    c.layerAlt = QColor(QStringLiteral("#FAFAFA"));
    c.cardHover = QColor(QStringLiteral("#F0F0F0"));
    c.stroke = QColor(QStringLiteral("#E5E5E5"));
    c.strokeStrong = QColor(QStringLiteral("#C8C8C8"));
    c.text = QColor(QStringLiteral("#1A1A1A"));
    c.textSecondary = QColor(QStringLiteral("#5F5F5F"));
    c.textDisabled = QColor(QStringLiteral("#A0A0A0"));
    c.accent = QColor(QStringLiteral("#0067C0"));
    c.accentHover = QColor(QStringLiteral("#1975C5"));
    c.accentPressed = QColor(QStringLiteral("#005A9E"));
    c.accentText = QColor(QStringLiteral("#FFFFFF"));
    c.accentSubtle = QColor(0, 103, 192, 28);
    c.controlBg = QColor(QStringLiteral("#FFFFFF"));
    c.controlHover = QColor(QStringLiteral("#F5F5F5"));
    c.controlPressed = QColor(QStringLiteral("#F0F0F0"));
    c.controlDisabled = QColor(QStringLiteral("#F5F5F5"));
    c.inputBg = QColor(QStringLiteral("#FFFFFF"));
    c.inputBorder = QColor(QStringLiteral("#C8C8C8"));
    c.scrollbar = QColor(QStringLiteral("#C2C2C2"));
    c.scrollbarHover = QColor(QStringLiteral("#8C8C8C"));
    return c;
}

Win11::Colors makeDarkColors()
{
    Win11::Colors c;
    c.windowBg = QColor(QStringLiteral("#202020"));
    c.sidebarBg = QColor(QStringLiteral("#272727"));
    c.layer = QColor(QStringLiteral("#2C2C2C"));
    c.layerAlt = QColor(QStringLiteral("#252525"));
    c.cardHover = QColor(QStringLiteral("#333333"));
    c.stroke = QColor(QStringLiteral("#3A3A3A"));
    c.strokeStrong = QColor(QStringLiteral("#565656"));
    c.text = QColor(QStringLiteral("#FFFFFF"));
    c.textSecondary = QColor(QStringLiteral("#C8C8C8"));
    c.textDisabled = QColor(QStringLiteral("#7A7A7A"));
    c.accent = QColor(QStringLiteral("#60CDFF"));
    c.accentHover = QColor(QStringLiteral("#7BD8FF"));
    c.accentPressed = QColor(QStringLiteral("#4CC2F1"));
    c.accentText = QColor(QStringLiteral("#000000"));
    c.accentSubtle = QColor(96, 205, 255, 38);
    c.controlBg = QColor(QStringLiteral("#2D2D2D"));
    c.controlHover = QColor(QStringLiteral("#353535"));
    c.controlPressed = QColor(QStringLiteral("#292929"));
    c.controlDisabled = QColor(QStringLiteral("#272727"));
    c.inputBg = QColor(QStringLiteral("#2D2D2D"));
    c.inputBorder = QColor(QStringLiteral("#565656"));
    c.scrollbar = QColor(QStringLiteral("#5C5C5C"));
    c.scrollbarHover = QColor(QStringLiteral("#808080"));
    return c;
}

QString cssColor(const QColor &c)
{
    if (c.alpha() == 255)
        return c.name(QColor::HexRgb);
    return QStringLiteral("rgba(%1, %2, %3, %4)")
        .arg(c.red())
        .arg(c.green())
        .arg(c.blue())
        .arg(QString::number(c.alphaF(), 'f', 3));
}

QString buildStyleSheet(const Win11::Colors &c, bool dark)
{
    const QString chevDown = dark ? QStringLiteral("chevron-down-light.png")
                                  : QStringLiteral("chevron-down-dark.png");
    const QString chevUp = dark ? QStringLiteral("chevron-up-light.png")
                                : QStringLiteral("chevron-up-dark.png");

    QString qss = QStringLiteral(R"QSS(
/* ---------- Windows 11 Fluent base ---------- */
QWidget {
    font-family: "Segoe UI Variable Text", "Microsoft YaHei UI", "Segoe UI", "PingFang SC", "Noto Sans CJK SC", sans-serif;
    font-size: 14px;
    color: @text@;
}
QMainWindow, QDialog, QMessageBox, QWidget#appRoot {
    background-color: @windowBg@;
}
QWidget#contentArea, QWidget#slotPage {
    background-color: @windowBg@;
}
QWidget#slotPage {
    background-color: transparent;
}
QLabel {
    background-color: transparent;
    color: @text@;
}
QLabel#h1 { font-size: 28px; font-weight: 600; }
QLabel#h2 { font-size: 20px; font-weight: 600; }
QLabel#h3 { font-size: 16px; font-weight: 600; }
QLabel#bodyStrong { font-size: 14px; font-weight: 600; }
QLabel#caption { font-size: 12px; color: @textSecondary@; }
QLabel#fieldLabel { font-size: 12px; color: @textSecondary@; font-weight: 600; }
QLabel#valueLabel { font-size: 14px; color: @text@; font-weight: 600; }
QLabel#statusPill {
    border-radius: 12px;
    padding: 4px 14px;
    font-size: 12px;
    font-weight: 600;
    background-color: @controlHover@;
    color: @textSecondary@;
    border: 1px solid @stroke@;
}
QLabel#statusPill[state="loaded"] {
    background-color: @accentSubtle@;
    color: @accent@;
    border: 1px solid @accent@;
}
QLabel#statusPill[state="error"] {
    background-color: rgba(196, 43, 28, 0.12);
    color: #C42B1C;
    border: 1px solid #C42B1C;
}

/* ---------- Fluent surfaces / cards ---------- */
QFrame#sidebar {
    background-color: @sidebarBg@;
    border: none;
    border-right: 1px solid @stroke@;
}
QFrame#card {
    background-color: @layer@;
    border: 1px solid @stroke@;
    border-radius: 8px;
}
QFrame#subCard {
    background-color: @layerAlt@;
    border: 1px solid @stroke@;
    border-radius: 6px;
}
QFrame#divider {
    background-color: @stroke@;
    border: none;
    min-height: 1px;
    max-height: 1px;
}

/* ---------- Fluent buttons ---------- */
QPushButton {
    background-color: @controlBg@;
    color: @text@;
    border: 1px solid @strokeStrong@;
    border-radius: 4px;
    padding: 5px 14px;
    min-height: 22px;
    font-size: 14px;
    font-weight: 500;
}
QPushButton:hover {
    background-color: @controlHover@;
}
QPushButton:pressed {
    background-color: @controlPressed@;
    color: @textSecondary@;
}
QPushButton:focus {
    border: 1px solid @accent@;
}
QPushButton:disabled {
    background-color: @controlDisabled@;
    border-color: @stroke@;
    color: @textDisabled@;
}
QPushButton#primaryButton {
    background-color: @accent@;
    color: @accentText@;
    border: 1px solid transparent;
    font-weight: 600;
}
QPushButton#primaryButton:hover {
    background-color: @accentHover@;
}
QPushButton#primaryButton:pressed {
    background-color: @accentPressed@;
}
QPushButton#primaryButton:disabled {
    background-color: @controlDisabled@;
    border-color: @stroke@;
    color: @textDisabled@;
}
QPushButton#linkButton {
    background: transparent;
    border: none;
    color: @accent@;
    padding: 4px 2px;
    min-height: 0;
    font-weight: 500;
    text-align: left;
}
QPushButton#linkButton:hover {
    color: @accentHover@;
    background: transparent;
}
QPushButton#linkButton:pressed {
    color: @accentPressed@;
    background: transparent;
}
QPushButton#navButton {
    background: transparent;
    border: none;
    border-left: 3px solid transparent;
    border-radius: 4px;
    padding: 8px 12px;
    text-align: left;
    font-weight: 500;
    color: @text@;
}
QPushButton#navButton:hover {
    background-color: @cardHover@;
}
QPushButton#navButton:pressed {
    background-color: @controlPressed@;
}
QPushButton#navButton[active="true"] {
    background-color: @accentSubtle@;
    border-left: 3px solid @accent@;
    color: @text@;
    font-weight: 600;
}
QPushButton#navButton:disabled {
    background: transparent;
    color: @textDisabled@;
}
QPushButton#slotButton {
    padding: 0px;
    min-height: 0px;
    border-radius: 4px;
    font-size: 12px;
    font-weight: 500;
}
QPushButton#slotButton:hover {
    border-color: @accent@;
    background-color: @accentSubtle@;
}
QPushButton#slotButtonLarge {
    padding: 0px;
    min-height: 0px;
    border-radius: 6px;
    font-size: 12px;
    font-weight: 500;
}
QPushButton#slotButtonLarge:hover {
    border-color: @accent@;
    background-color: @accentSubtle@;
}

/* ---------- Fluent inputs ---------- */
QLineEdit, QSpinBox, QComboBox {
    background-color: @inputBg@;
    color: @text@;
    border: 1px solid @inputBorder@;
    border-radius: 4px;
    padding: 5px 10px;
    min-height: 22px;
    selection-background-color: @accent@;
    selection-color: @accentText@;
}
QLineEdit:hover, QSpinBox:hover, QComboBox:hover {
    border-color: @strokeStrong@;
}
QLineEdit:focus, QSpinBox:focus, QComboBox:focus, QComboBox:on {
    border: 1px solid @accent@;
    border-bottom: 2px solid @accent@;
}
QLineEdit:disabled, QSpinBox:disabled, QComboBox:disabled {
    background-color: @controlDisabled@;
    color: @textDisabled@;
    border-color: @stroke@;
}
QComboBox {
    padding-right: 28px;
}
QComboBox::drop-down {
    subcontrol-origin: padding;
    subcontrol-position: center right;
    width: 28px;
    border: none;
    background: transparent;
}
QComboBox::down-arrow {
    image: url(:/icons/@chevDown@);
    width: 12px;
    height: 12px;
}
QComboBox::down-arrow:disabled {
    image: none;
}
QComboBox QAbstractItemView {
    background-color: @layer@;
    color: @text@;
    border: 1px solid @strokeStrong@;
    border-radius: 6px;
    padding: 4px;
    outline: 0;
    selection-background-color: @accentSubtle@;
    selection-color: @text@;
}
QComboBox QAbstractItemView::item {
    padding: 5px 8px;
    min-height: 22px;
}
QSpinBox {
    padding-right: 26px;
}
QSpinBox::up-button, QSpinBox::down-button {
    subcontrol-origin: border;
    width: 24px;
    border-left: 1px solid @stroke@;
    background: transparent;
}
QSpinBox::up-button {
    subcontrol-position: top right;
    border-top-right-radius: 4px;
}
QSpinBox::down-button {
    subcontrol-position: bottom right;
    border-bottom-right-radius: 4px;
}
QSpinBox::up-button:hover, QSpinBox::down-button:hover {
    background-color: @controlHover@;
}
QSpinBox::up-arrow {
    image: url(:/icons/@chevUp@);
    width: 10px;
    height: 10px;
}
QSpinBox::down-arrow {
    image: url(:/icons/@chevDown@);
    width: 10px;
    height: 10px;
}

/* ---------- Fluent tabs ---------- */
QTabWidget::pane {
    border: 1px solid @stroke@;
    border-radius: 8px;
    background-color: @layer@;
    top: -1px;
}
QTabWidget::tab-bar {
    left: 8px;
}
QTabBar {
    background: transparent;
}
QTabBar::tab {
    background: transparent;
    color: @textSecondary@;
    padding: 8px 14px;
    margin-right: 4px;
    border: none;
    border-bottom: 2px solid transparent;
    font-weight: 500;
}
QTabBar::tab:hover {
    color: @text@;
    background-color: @cardHover@;
    border-radius: 4px;
}
QTabBar::tab:selected {
    color: @text@;
    border-bottom: 2px solid @accent@;
    font-weight: 600;
}

/* ---------- Fluent scrollbars ---------- */
QScrollBar:vertical {
    background: transparent;
    width: 14px;
    margin: 2px;
}
QScrollBar::handle:vertical {
    background: @scrollbar@;
    min-height: 28px;
    border-radius: 4px;
    margin: 0px 3px;
}
QScrollBar::handle:vertical:hover {
    background: @scrollbarHover@;
}
QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
    height: 0px;
    background: none;
}
QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical {
    background: none;
}
QScrollBar:horizontal {
    background: transparent;
    height: 14px;
    margin: 2px;
}
QScrollBar::handle:horizontal {
    background: @scrollbar@;
    min-width: 28px;
    border-radius: 4px;
    margin: 3px 0px;
}
QScrollBar::handle:horizontal:hover {
    background: @scrollbarHover@;
}
QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal {
    width: 0px;
    background: none;
}
QScrollBar::add-page:horizontal, QScrollBar::sub-page:horizontal {
    background: none;
}

/* ---------- Tooltips / menus / misc ---------- */
QToolTip {
    background-color: @layer@;
    color: @text@;
    border: 1px solid @strokeStrong@;
    padding: 4px 8px;
    font-size: 12px;
}
QMenu {
    background-color: @layer@;
    border: 1px solid @strokeStrong@;
    border-radius: 8px;
    padding: 4px;
}
QMenu::item {
    padding: 6px 24px 6px 12px;
    border-radius: 4px;
}
QMenu::item:selected {
    background-color: @cardHover@;
}
QScrollArea {
    background: transparent;
    border: none;
}
)QSS");

    qss.replace(QStringLiteral("@windowBg@"), cssColor(c.windowBg));
    qss.replace(QStringLiteral("@sidebarBg@"), cssColor(c.sidebarBg));
    qss.replace(QStringLiteral("@layerAlt@"), cssColor(c.layerAlt));
    qss.replace(QStringLiteral("@layer@"), cssColor(c.layer));
    qss.replace(QStringLiteral("@cardHover@"), cssColor(c.cardHover));
    qss.replace(QStringLiteral("@strokeStrong@"), cssColor(c.strokeStrong));
    qss.replace(QStringLiteral("@stroke@"), cssColor(c.stroke));
    qss.replace(QStringLiteral("@textSecondary@"), cssColor(c.textSecondary));
    qss.replace(QStringLiteral("@textDisabled@"), cssColor(c.textDisabled));
    qss.replace(QStringLiteral("@text@"), cssColor(c.text));
    qss.replace(QStringLiteral("@accentHover@"), cssColor(c.accentHover));
    qss.replace(QStringLiteral("@accentPressed@"), cssColor(c.accentPressed));
    qss.replace(QStringLiteral("@accentSubtle@"), cssColor(c.accentSubtle));
    qss.replace(QStringLiteral("@accentText@"), cssColor(c.accentText));
    qss.replace(QStringLiteral("@accent@"), cssColor(c.accent));
    qss.replace(QStringLiteral("@controlHover@"), cssColor(c.controlHover));
    qss.replace(QStringLiteral("@controlPressed@"), cssColor(c.controlPressed));
    qss.replace(QStringLiteral("@controlDisabled@"), cssColor(c.controlDisabled));
    qss.replace(QStringLiteral("@controlBg@"), cssColor(c.controlBg));
    qss.replace(QStringLiteral("@inputBorder@"), cssColor(c.inputBorder));
    qss.replace(QStringLiteral("@inputBg@"), cssColor(c.inputBg));
    qss.replace(QStringLiteral("@scrollbarHover@"), cssColor(c.scrollbarHover));
    qss.replace(QStringLiteral("@scrollbar@"), cssColor(c.scrollbar));
    qss.replace(QStringLiteral("@chevDown@"), chevDown);
    qss.replace(QStringLiteral("@chevUp@"), chevUp);
    return qss;
}

QPalette buildPalette(const Win11::Colors &c, bool dark)
{
    QPalette p;
    p.setColor(QPalette::Window, c.windowBg);
    p.setColor(QPalette::WindowText, c.text);
    p.setColor(QPalette::Base, c.inputBg);
    p.setColor(QPalette::AlternateBase, c.layerAlt);
    p.setColor(QPalette::Text, c.text);
    p.setColor(QPalette::PlaceholderText, c.textSecondary);
    p.setColor(QPalette::Button, c.controlBg);
    p.setColor(QPalette::ButtonText, c.text);
    p.setColor(QPalette::BrightText, dark ? Qt::black : Qt::white);
    p.setColor(QPalette::Highlight, c.accent);
    p.setColor(QPalette::HighlightedText, c.accentText);
    p.setColor(QPalette::ToolTipBase, c.layer);
    p.setColor(QPalette::ToolTipText, c.text);
    p.setColor(QPalette::Link, c.accent);
    p.setColor(QPalette::LinkVisited, c.accentPressed);
    p.setColor(QPalette::Light, c.layer);
    p.setColor(QPalette::Midlight, c.layerAlt);
    p.setColor(QPalette::Mid, c.stroke);
    p.setColor(QPalette::Dark, c.strokeStrong);
    p.setColor(QPalette::Shadow, dark ? QColor(0, 0, 0, 160) : QColor(0, 0, 0, 60));
    p.setColor(QPalette::Disabled, QPalette::Text, c.textDisabled);
    p.setColor(QPalette::Disabled, QPalette::WindowText, c.textDisabled);
    p.setColor(QPalette::Disabled, QPalette::ButtonText, c.textDisabled);
    p.setColor(QPalette::Disabled, QPalette::Highlight, c.controlPressed);
    p.setColor(QPalette::Disabled, QPalette::HighlightedText, c.textDisabled);
    return p;
}

#ifdef _WIN32
COLORREF toColorRef(const QColor &c)
{
    return RGB(c.red(), c.green(), c.blue());
}
#endif

class ThemeWatcher : public QObject
{
public:
    explicit ThemeWatcher(QObject *parent) : QObject(parent) {}

protected:
    bool eventFilter(QObject *obj, QEvent *event) override
    {
        if (event->type() == QEvent::Show && obj->isWidgetType())
        {
            QWidget *w = static_cast<QWidget *>(obj);
            if (w->isWindow())
                Win11::polish(w);
        }
        return QObject::eventFilter(obj, event);
    }
};

void updateDecorations(const Win11::Colors &c)
{
    for (QWidget *w : QApplication::allWidgets())
    {
        if (QPushButton *button = qobject_cast<QPushButton *>(w))
        {
            const QString kind = button->property("win11NavIcon").toString();
            if (!kind.isEmpty())
                button->setIcon(Win11::navIcon(kind));
        }
        if (w->property("win11Card").toBool())
        {
            if (auto *effect = qobject_cast<QGraphicsDropShadowEffect *>(w->graphicsEffect()))
                effect->setColor(Win11::isDarkMode() ? QColor(0, 0, 0, 90) : QColor(0, 0, 0, 24));
        }
    }
    Q_UNUSED(c);
}
} // namespace

namespace Win11
{
bool isDarkMode()
{
    const QStyleHints *hints = QGuiApplication::styleHints();
    return hints && hints->colorScheme() == Qt::ColorScheme::Dark;
}

bool isWindows11()
{
#ifdef _WIN32
    // Windows 11 reports kernel version 10.0.<build>, build >= 22000.
    // QSysInfo::kernelVersion() reflects the real build even when the
    // application has no Windows 11 compatibility manifest.
    const QString kernel = QSysInfo::kernelVersion();
    const QStringList parts = kernel.split(QLatin1Char('.'));
    if (parts.size() >= 3)
    {
        bool ok = false;
        const int build = parts.at(2).toInt(&ok);
        if (ok)
            return build >= 22000;
    }
    return QSysInfo::productType() == QLatin1String("windows") &&
           QSysInfo::productVersion() == QLatin1String("11");
#else
    return false;
#endif
}

QString platformThemeName()
{
    return isWindows11() ? QStringLiteral("Windows 11 Fluent Design (WinUI 3)")
                         : QStringLiteral("Windows 10 兼容模式 (Fluent 视觉样式)");
}

const Colors &colors()
{
    static const Colors light = makeLightColors();
    static const Colors dark = makeDarkColors();
    return isDarkMode() ? dark : light;
}

QIcon appIcon()
{
    QIcon icon(QStringLiteral(":/icons/app.ico"));
    if (icon.isNull())
        icon = QIcon(QStringLiteral(":/icons/app_256.png"));
    return icon;
}

QIcon navIcon(const QString &kind)
{
    const QColor color = colors().text;
    const int S = 40;
    QPixmap pm(S, S);
    pm.fill(Qt::transparent);

    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing, true);
    QPen pen(color, 3.2);
    pen.setCapStyle(Qt::RoundCap);
    pen.setJoinStyle(Qt::RoundJoin);
    p.setPen(pen);
    p.setBrush(Qt::NoBrush);

    if (kind == QLatin1String("person"))
    {
        p.drawEllipse(QRectF(14.5, 5.5, 11, 11));
        p.drawArc(QRectF(6.5, 18.5, 27, 24), 25 * 16, 130 * 16);
    }
    else if (kind == QLatin1String("backpack"))
    {
        p.drawRoundedRect(QRectF(10, 13, 20, 21), 5, 5);
        p.drawArc(QRectF(14, 4.5, 12, 14), 0, 180 * 16);
        p.drawLine(QPointF(10, 21), QPointF(30, 21));
        p.drawLine(QPointF(17, 26.5), QPointF(23, 26.5));
    }
    else if (kind == QLatin1String("pouch"))
    {
        p.drawRoundedRect(QRectF(10.5, 13.5, 19, 20), 8, 8);
        p.drawArc(QRectF(13.5, 4, 13, 15), 0, 180 * 16);
        p.drawLine(QPointF(15.5, 24), QPointF(24.5, 24));
    }
    else if (kind == QLatin1String("chest"))
    {
        p.drawRoundedRect(QRectF(6.5, 14.5, 27, 19), 4, 4);
        p.drawLine(QPointF(6.5, 22), QPointF(33.5, 22));
        p.drawRoundedRect(QRectF(18, 19, 4, 7), 1, 1);
    }
    else if (kind == QLatin1String("box"))
    {
        p.drawRoundedRect(QRectF(7.5, 9.5, 25, 25), 5, 5);
        p.drawLine(QPointF(7.5, 18.5), QPointF(32.5, 18.5));
        p.drawLine(QPointF(20, 18.5), QPointF(20, 34.5));
        p.drawLine(QPointF(15, 25), QPointF(25, 25));
    }
    else if (kind == QLatin1String("folder"))
    {
        QPainterPath path;
        path.moveTo(5.5, 12.5);
        path.lineTo(15.5, 12.5);
        path.lineTo(18.5, 15.5);
        path.lineTo(34.5, 15.5);
        path.lineTo(34.5, 31);
        path.lineTo(5.5, 31);
        path.closeSubpath();
        p.drawPath(path);
        p.drawLine(QPointF(5.5, 20), QPointF(34.5, 20));
    }
    else if (kind == QLatin1String("save"))
    {
        p.drawRoundedRect(QRectF(6.5, 6.5, 27, 27), 4, 4);
        p.drawLine(QPointF(13, 6.5), QPointF(13, 16.5));
        p.drawLine(QPointF(13, 16.5), QPointF(27, 16.5));
        p.drawLine(QPointF(27, 16.5), QPointF(27, 6.5));
        p.drawRoundedRect(QRectF(12.5, 22.5, 15, 11), 2, 2);
    }
    else if (kind == QLatin1String("settings"))
    {
        p.drawEllipse(QRectF(14, 14, 12, 12));
        for (int i = 0; i < 8; ++i)
        {
            p.save();
            p.translate(20, 20);
            p.rotate(i * 45);
            p.drawLine(QPointF(0, -14.5), QPointF(0, -10.5));
            p.restore();
        }
    }
    else if (kind == QLatin1String("info"))
    {
        p.drawEllipse(QRectF(6.5, 6.5, 27, 27));
        p.drawLine(QPointF(20, 18.5), QPointF(20, 28));
        p.setBrush(color);
        p.drawEllipse(QRectF(18.2, 11.2, 3.6, 3.6));
    }
    else if (kind == QLatin1String("stats"))
    {
        p.drawRoundedRect(QRectF(7.5, 22, 5, 12), 1.5, 1.5);
        p.drawRoundedRect(QRectF(17.5, 14, 5, 20), 1.5, 1.5);
        p.drawRoundedRect(QRectF(27.5, 8, 5, 26), 1.5, 1.5);
    }
    else
    {
        p.drawEllipse(QRectF(8, 8, 24, 24));
    }

    p.end();
    return QIcon(pm);
}

void installTheme(QApplication &app)
{
    static bool installed = false;
    if (installed)
        return;
    installed = true;

    const QStringList keys = QStyleFactory::keys();
    QString styleKey;
    if (isWindows11())
    {
        for (const QString &key : keys)
        {
            if (key.compare(QStringLiteral("windows11"), Qt::CaseInsensitive) == 0)
            {
                styleKey = key;
                break;
            }
        }
    }
    if (styleKey.isEmpty())
    {
        for (const QString &key : keys)
        {
            if (key.compare(QStringLiteral("windowsvista"), Qt::CaseInsensitive) == 0)
            {
                styleKey = key;
                break;
            }
        }
    }
    if (!styleKey.isEmpty())
    {
        QApplication::setStyle(QStyleFactory::create(styleKey));
    }
    else if (keys.contains(QStringLiteral("Fusion")))
    {
        QApplication::setStyle(QStyleFactory::create(QStringLiteral("Fusion")));
    }

    QFont font;
    font.setFamilies(QStringList{
        QStringLiteral("Segoe UI Variable Text"),
        QStringLiteral("Microsoft YaHei UI"),
        QStringLiteral("Segoe UI"),
        QStringLiteral("PingFang SC"),
        QStringLiteral("Noto Sans CJK SC"),
        QStringLiteral("sans-serif"),
    });
    font.setPixelSize(14);
    app.setFont(font);

    applyTheme(app);

    ThemeWatcher *watcher = new ThemeWatcher(&app);
    app.installEventFilter(watcher);

    QObject::connect(QGuiApplication::styleHints(), &QStyleHints::colorSchemeChanged,
                     &app, [&app](Qt::ColorScheme) { applyTheme(app); });

#ifdef _WIN32
    SetCurrentProcessExplicitAppUserModelID(L"Resher.MH3U.SaveEditor");
#endif
}

void applyTheme(QApplication &app)
{
    const bool dark = isDarkMode();
    const Colors c = colors();
    app.setPalette(buildPalette(c, dark));
    app.setStyleSheet(buildStyleSheet(c, dark));
    updateDecorations(c);
    for (QWidget *w : QApplication::topLevelWidgets())
        polish(w);
}

void polish(QWidget *window)
{
    if (!window)
        return;
    window->setAttribute(Qt::WA_StyledBackground, true);
    window->setWindowIcon(appIcon());

#ifdef _WIN32
    if (!window->isWindow())
        return;
    HWND hwnd = reinterpret_cast<HWND>(window->winId());
    if (!hwnd)
        return;

    const Colors c = colors();
    const bool dark = isDarkMode();

    BOOL darkFlag = dark ? TRUE : FALSE;
    if (FAILED(DwmSetWindowAttribute(hwnd, kDwmwaUseImmersiveDarkMode, &darkFlag, sizeof(darkFlag))))
        DwmSetWindowAttribute(hwnd, kDwmwaUseImmersiveDarkModeLegacy, &darkFlag, sizeof(darkFlag));

    if (isWindows11())
    {
        // These DWM attributes (rounded corners, caption/border/text colors) exist
        // only on Windows 11; skip them on Windows 10 to avoid needless failures.
        DWORD corner = kDwmwcpRound;
        DwmSetWindowAttribute(hwnd, kDwmwaWindowCornerPreference, &corner, sizeof(corner));

        COLORREF caption = toColorRef(c.windowBg);
        DwmSetWindowAttribute(hwnd, kDwmwaCaptionColor, &caption, sizeof(caption));

        COLORREF border = toColorRef(c.stroke);
        DwmSetWindowAttribute(hwnd, kDwmwaBorderColor, &border, sizeof(border));

        COLORREF textColor = toColorRef(c.text);
        DwmSetWindowAttribute(hwnd, kDwmwaTextColor, &textColor, sizeof(textColor));
    }
#else
    Q_UNUSED(window);
#endif
}

QLabel *makeTitle(const QString &text, QWidget *parent)
{
    QLabel *label = new QLabel(text, parent);
    label->setObjectName(QStringLiteral("h2"));
    return label;
}

QLabel *makeSectionTitle(const QString &text, QWidget *parent)
{
    QLabel *label = new QLabel(text, parent);
    label->setObjectName(QStringLiteral("h3"));
    return label;
}

QLabel *makeCaption(const QString &text, QWidget *parent)
{
    QLabel *label = new QLabel(text, parent);
    label->setObjectName(QStringLiteral("caption"));
    label->setWordWrap(true);
    return label;
}

QLabel *makeFieldLabel(const QString &text, QWidget *parent)
{
    QLabel *label = new QLabel(text, parent);
    label->setObjectName(QStringLiteral("fieldLabel"));
    return label;
}

QLabel *makeValueLabel(const QString &text, QWidget *parent)
{
    QLabel *label = new QLabel(text, parent);
    label->setObjectName(QStringLiteral("valueLabel"));
    label->setTextInteractionFlags(Qt::TextSelectableByMouse);
    return label;
}

QFrame *makeCard(QWidget *parent)
{
    QFrame *card = new QFrame(parent);
    card->setObjectName(QStringLiteral("card"));
    card->setAttribute(Qt::WA_StyledBackground, true);
    card->setProperty("win11Card", true);
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(card);
    shadow->setBlurRadius(20);
    shadow->setOffset(0, 2);
    shadow->setColor(isDarkMode() ? QColor(0, 0, 0, 90) : QColor(0, 0, 0, 24));
    card->setGraphicsEffect(shadow);
    return card;
}

QPushButton *makeButton(const QString &text, bool primary, QWidget *parent)
{
    QPushButton *button = new QPushButton(text, parent);
    if (primary)
        button->setObjectName(QStringLiteral("primaryButton"));
    button->setCursor(Qt::PointingHandCursor);
    return button;
}

QPushButton *makeNavButton(const QString &text, const QString &iconName, QWidget *parent)
{
    QPushButton *button = new QPushButton(text, parent);
    button->setObjectName(QStringLiteral("navButton"));
    button->setCursor(Qt::PointingHandCursor);
    button->setIcon(navIcon(iconName));
    button->setIconSize(QSize(20, 20));
    button->setMinimumHeight(38);
    button->setProperty("win11NavIcon", iconName);
    button->setAutoDefault(false);
    return button;
}

QPushButton *makeLinkButton(const QString &text, QWidget *parent)
{
    QPushButton *button = new QPushButton(text, parent);
    button->setObjectName(QStringLiteral("linkButton"));
    button->setCursor(Qt::PointingHandCursor);
    button->setFlat(true);
    return button;
}

QVBoxLayout *createDialogLayout(QWidget *dialog, const QString &title, const QString &subtitle)
{
    dialog->setAttribute(Qt::WA_StyledBackground, true);
    QVBoxLayout *root = new QVBoxLayout(dialog);
    root->setContentsMargins(24, 24, 24, 24);
    root->setSpacing(8);

    if (!title.isEmpty())
        root->addWidget(makeTitle(title, dialog));
    if (!subtitle.isEmpty())
        root->addWidget(makeCaption(subtitle, dialog));

    root->addSpacing(8);
    return root;
}

DialogButtons addDialogButtons(QWidget *dialog, const QString &saveText)
{
    QVBoxLayout *root = qobject_cast<QVBoxLayout *>(dialog->layout());
    if (root)
        root->addStretch(1);

    QHBoxLayout *row = new QHBoxLayout();
    row->setContentsMargins(0, 0, 0, 0);
    row->setSpacing(8);
    row->addStretch(1);

    QPushButton *cancel = makeButton(QStringLiteral("取消"), false, dialog);
    cancel->setAutoDefault(false);

    QPushButton *save = makeButton(saveText, true, dialog);
    save->setDefault(true);
    save->setAutoDefault(true);

    row->addWidget(cancel);
    row->addWidget(save);

    if (root)
    {
        root->addSpacing(8);
        root->addLayout(row);
    }
    return DialogButtons{save, cancel};
}
} // namespace Win11
