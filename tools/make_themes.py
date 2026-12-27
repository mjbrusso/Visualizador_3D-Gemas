#!/usr/bin/env python3
"""Gera themes/gems-light.qss e themes/gems-dark.qss a partir de um único template."""

from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
THEMES_DIR = ROOT / "themes"

LIGHT_TOKENS = {
    "bg": "#F3F3F8",
    "card": "#FFFFFF",
    "border": "#DADCE8",
    "text": "#1F2033",
    "muted": "#5F6080",
    "accent": "#5B4FC7",
    "strong": "#5B4FC7",
    "soft": "#E6E2FF",
    "hover": "#ECECF6",
    "track": "#DADCE8",
    "field": "#ECECF4",
    "icon": "#43445F",
    "icon_on": "#5B4FC7",
    "icon_off": "#B4B5C8",
    "strong_hover": "#4D42B0",
    "overlay": "rgba(255,255,255,235)",
}

DARK_TOKENS = {
    "bg": "#12121A",
    "card": "#1C1D2A",
    "border": "#2A2B3D",
    "text": "#E8E8F2",
    "muted": "#A3A4BF",
    "accent": "#A79BFF",
    "strong": "#5B4FC7",
    "soft": "#2E2A55",
    "hover": "#262839",
    "track": "#2E3044",
    "field": "#13131C",
    "icon": "#C9CAE0",
    "icon_on": "#A79BFF",
    "icon_off": "#4A4B63",
    "strong_hover": "#6A5ED6",
    "overlay": "rgba(28,29,42,235)",
}

TEMPLATE = """* { font-family: "Inter", "Segoe UI", "Noto Sans", "DejaVu Sans", sans-serif; }
QMainWindow, QWidget#centralwidget, QWidget#leftPanel, QWidget#rightPanel { background: @bg@; color: @text@; }
QLabel { color: @text@; background: transparent; }
QLabel:disabled { color: @muted@; }
QLabel[muted="true"] { color: @muted@; }
QToolTip { background: @card@; color: @text@; border: 1px solid @border@; padding: 4px 8px; }
QMenuBar { background: @bg@; color: @text@; padding: 3px 8px; }
QMenuBar::item { padding: 5px 10px; border-radius: 6px; background: transparent; }
QMenuBar::item:selected { background: @hover@; }
QMenu { background: @card@; color: @text@; border: 1px solid @border@; border-radius: 10px; padding: 6px; }
QMenu::item { padding: 7px 28px 7px 14px; border-radius: 6px; }
QMenu::item:selected { background: @soft@; }
QMenu::item:disabled { color: @muted@; }
QMenu::separator { height: 1px; background: @border@; margin: 5px 8px; }
QToolBar { background: @card@; border: 0; border-top: 1px solid @border@; border-bottom: 1px solid @border@; padding: 6px 14px; spacing: 4px; }
QToolBar::separator { width: 1px; background: @border@; margin: 8px; }
QToolButton { border: 0; border-radius: 8px; padding: 7px; background: transparent; }
QToolButton:hover { background: @hover@; }
QToolButton:checked, QToolButton:pressed { background: @soft@; }
QStatusBar { background: @bg@; color: @muted@; }
QStatusBar::item { border: 0; }
QGroupBox { background: @card@; border: 1px solid @border@; border-radius: 12px; margin: 0; padding: 38px 14px 14px 14px; }
QGroupBox::title { subcontrol-origin: border; subcontrol-position: top left; left: 14px; top: 14px; padding: 0; color: @muted@; font-size: 8pt; font-weight: 700; background: transparent; }
QFrame#segmentedFrame { background: @field@; border: 0; border-radius: 10px; }
QPushButton#checkBoxGema, QPushButton#checkBoxPreForma, QPushButton#checkBoxModelo { background: transparent; color: @muted@; border: 0; border-radius: 8px; padding: 7px 4px; font-weight: 500; }
QPushButton#checkBoxGema:hover, QPushButton#checkBoxPreForma:hover, QPushButton#checkBoxModelo:hover { color: @text@; }
QPushButton#checkBoxGema:checked, QPushButton#checkBoxPreForma:checked, QPushButton#checkBoxModelo:checked { background: @strong@; color: #FFFFFF; }
QPushButton#checkBoxGema:disabled, QPushButton#checkBoxPreForma:disabled, QPushButton#checkBoxModelo:disabled { color: @border@; }
QSlider::groove:horizontal { height: 4px; background: @track@; border-radius: 2px; }
QSlider::sub-page:horizontal { background: @strong@; border-radius: 2px; }
QSlider::handle:horizontal { background: @card@; border: 2px solid @strong@; width: 12px; height: 12px; margin: -7px 0; border-radius: 8px; }
QSlider::handle:horizontal:disabled { border-color: @border@; }
QLabel#labelAlphaValue { font-family: "JetBrains Mono", "DejaVu Sans Mono", monospace; }
QTreeWidget#treeWidgetModels { background: transparent; border: 0; outline: 0; }
QTabWidget#viewerTabWidget { background: @bg@; }
QTabWidget#viewerTabWidget::pane { background: @card@; border: 1px solid @border@; border-radius: 12px; }
QWidget#mainViewTab, QWidget#otherViewTab, QWidget#viewTitleBox, QWidget#viewerControlsHost { background: transparent; }
QTabWidget#viewerTabWidget::tab-bar { alignment: left; }
QTabBar { background: transparent; qproperty-drawBase: 0; }
QTabBar::tab { background: transparent; color: @muted@; padding: 7px 16px; margin: 0 4px 10px 0; border: 0; border-radius: 8px; font-weight: 500; }
QTabBar::tab:hover { color: @text@; background: @hover@; }
QTabBar::tab:selected { color: @accent@; background: @soft@; font-weight: 600; }
QLabel#lblVisaoCaption { color: @muted@; font-size: 8pt; font-weight: 700; }
QLabel#lblVisaoPrincipal { font-size: 16pt; font-weight: 700; }
QLabel#lblOutrasVisoes { font-size: 13pt; font-weight: 700; }
QFrame#viewerControls { background: @overlay@; border: 1px solid @border@; border-radius: 10px; }
QFrame#viewerControls QToolButton { padding: 6px; }
QLabel#labelCrown, QLabel#labelGirdle, QLabel#labelPavilion, QLabel#labelHeightTotal, QLabel#labelTableM1, QLabel#labelTableM2, QLabel#labelGirdleL1, QLabel#labelGirdleL2 { font-family: "JetBrains Mono", "DejaVu Sans Mono", monospace; }
QFrame#lineTotal { border: 0; background: @border@; min-height: 1px; max-height: 1px; }
QDialog { background: @bg@; color: @text@; }
QFrame[card="true"] { background: @card@; border: 1px solid @border@; border-radius: 12px; }
QFrame[logoBox="true"] { background: #FFFFFF; border: 1px solid @border@; border-radius: 8px; }
QFrame[iconBadge="true"] { background: @soft@; border: 0; border-radius: 12px; }
QLabel[badge="true"] { background: @soft@; color: @accent@; border-radius: 6px; padding: 2px 8px; font-family: "JetBrains Mono", "DejaVu Sans Mono", monospace; font-size: 8.5pt; font-weight: 700; }
QLabel[sectionTitle="true"] { color: @muted@; font-size: 8pt; font-weight: 700; }
QLabel[dialogTitle="true"] { color: @text@; font-size: 16pt; font-weight: 700; }
QLabel[cardTitle="true"] { color: @text@; font-size: 10.5pt; font-weight: 700; }
QLabel[link="true"] { color: @accent@; }
QTabWidget#aboutTabWidget { background: transparent; }
QTabWidget#aboutTabWidget::pane { background: transparent; border: 0; }
QTabWidget#aboutTabWidget::tab-bar { alignment: left; }
QScrollArea { background: transparent; border: 0; }
QScrollArea > QWidget > QWidget { background: transparent; }
QPlainTextEdit { background: @card@; color: @text@; border: 1px solid @border@; border-radius: 10px; padding: 10px; font-family: "JetBrains Mono", "DejaVu Sans Mono", monospace; font-size: 9pt; }
QPushButton { background: @card@; color: @text@; border: 1px solid @border@; border-radius: 8px; padding: 7px 14px; font-weight: 500; }
QPushButton:hover { background: @hover@; }
QPushButton:pressed { background: @soft@; }
QPushButton:disabled { color: @muted@; }
QPushButton[primary="true"] { background: @strong@; color: #FFFFFF; border: 0; padding: 7px 18px; font-weight: 600; }
QPushButton[primary="true"]:hover { background: @strong_hover@; }
QScrollBar:vertical { background: transparent; width: 8px; margin: 2px 0; }
QScrollBar::handle:vertical { background: @track@; border-radius: 4px; min-height: 24px; }
QScrollBar::handle:vertical:hover { background: @muted@; }
QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }
QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical { background: transparent; }
"""


def render_theme(name: str, tokens: dict[str, str]) -> str:
    header_pairs = " ".join(f"{k}={v};" for k, v in tokens.items())
    body = TEMPLATE
    for key, value in tokens.items():
        body = body.replace(f"@{key}@", value)
    return f"/* Generated by tools/make_themes.py — {name} theme */\n/*@tokens {header_pairs} @*/\n{body}"


def main() -> None:
    THEMES_DIR.mkdir(parents=True, exist_ok=True)
    (THEMES_DIR / "gems-light.qss").write_text(
        render_theme("light", LIGHT_TOKENS), encoding="utf-8"
    )
    (THEMES_DIR / "gems-dark.qss").write_text(
        render_theme("dark", DARK_TOKENS), encoding="utf-8"
    )
    print("Generated gems-light.qss and gems-dark.qss")


if __name__ == "__main__":
    main()
