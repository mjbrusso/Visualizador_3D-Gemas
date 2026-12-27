#include "gemwidgets.hpp"

#include <QFile>
#include <QFontMetricsF>
#include <QLineF>
#include <QLocale>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPixmap>
#include <QRegularExpression>
#include <QSvgRenderer>
#include <QVector3D>
#include <algorithm>
#include <vector>

namespace {

QColor parseColor(const QString& raw)
{
    const QString s = raw.trimmed();
    if (s.startsWith(QLatin1String("rgba("), Qt::CaseInsensitive) && s.endsWith(QLatin1Char(')'))) {
        static const QRegularExpression rgbaRe(
            QStringLiteral(R"(^rgba\(\s*(\d+)\s*,\s*(\d+)\s*,\s*(\d+)\s*,\s*(\d+)\s*\)$)"),
            QRegularExpression::CaseInsensitiveOption);
        const auto m = rgbaRe.match(s);
        if (m.hasMatch()) {
            return QColor(m.captured(1).toInt(),
                          m.captured(2).toInt(),
                          m.captured(3).toInt(),
                          m.captured(4).toInt());
        }
        return QColor(Qt::magenta);
    }

    const QColor c(s);
    return c.isValid() ? c : QColor(Qt::magenta);
}

} // namespace

QColor GemTheme::color(const QString& key) const
{
    return colors.value(key, QColor(Qt::magenta));
}

GemTheme GemTheme::fromQss(const QString& qss)
{
    GemTheme theme;
    static const QRegularExpression blockRe(QStringLiteral(R"(/\*@tokens(.*?)@\*/)"));
    const auto blockMatch = blockRe.match(qss);
    if (!blockMatch.hasMatch()) {
        return theme;
    }

    static const QRegularExpression pairRe(QStringLiteral(R"((\w+)\s*=\s*([^;]+);)"));
    auto it = pairRe.globalMatch(blockMatch.captured(1));
    while (it.hasNext()) {
        const auto m = it.next();
        theme.colors.insert(m.captured(1), parseColor(m.captured(2)));
    }
    return theme;
}

QIcon makeThemedIcon(const QString& name, const GemTheme& theme, int size)
{
    QFile file(QStringLiteral(":/icons/%1.svg").arg(name));
    if (!file.open(QIODevice::ReadOnly)) {
        return {};
    }
    const QByteArray rawSvg = file.readAll();

    QIcon icon;
    const qreal dpr = 2.0;
    auto renderForColor = [&](const QColor& color) {
        QByteArray svg = rawSvg;
        svg.replace("currentColor", color.name(QColor::HexRgb).toLatin1());
        QSvgRenderer renderer(svg);
        const int px = qRound(size * dpr);
        QPixmap pm(px, px);
        pm.fill(Qt::transparent);
        QPainter painter(&pm);
        renderer.render(&painter, QRectF(0, 0, px, px));
        painter.end();
        pm.setDevicePixelRatio(dpr);
        return pm;
    };

    icon.addPixmap(renderForColor(theme.color(QStringLiteral("icon"))), QIcon::Normal, QIcon::Off);
    icon.addPixmap(renderForColor(theme.color(QStringLiteral("text"))), QIcon::Active, QIcon::Off);
    icon.addPixmap(renderForColor(theme.color(QStringLiteral("icon_on"))), QIcon::Normal, QIcon::On);
    icon.addPixmap(renderForColor(theme.color(QStringLiteral("icon_on"))), QIcon::Active, QIcon::On);
    icon.addPixmap(renderForColor(theme.color(QStringLiteral("icon_off"))), QIcon::Disabled, QIcon::Off);
    icon.addPixmap(renderForColor(theme.color(QStringLiteral("icon_off"))), QIcon::Disabled, QIcon::On);
    return icon;
}

YieldGauge::YieldGauge(QWidget* parent)
    : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Minimum);
    setAccessibleName(tr("Aproveitamento"));
    setAccessibleDescription(tr("Aproveitamento: sem dados"));
}

void YieldGauge::setTheme(const GemTheme& theme)
{
    theme_ = theme;
    update();
}

void YieldGauge::setValue(double percent)
{
    value_ = std::clamp(percent, 0.0, 100.0);
    hasValue_ = true;
    setAccessibleDescription(
        tr("Aproveitamento: %1 %").arg(QLocale().toString(value_, 'f', 1)));
    update();
}

void YieldGauge::clear()
{
    value_ = 0.0;
    hasValue_ = false;
    setAccessibleDescription(tr("Aproveitamento: sem dados"));
    update();
}

QSize YieldGauge::sizeHint() const
{
    return QSize(200, 176);
}

void YieldGauge::paintEvent(QPaintEvent* /*event*/)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    const qreal d = std::min({ 136.0, width() - 24.0, height() - 24.0 });
    if (d <= 24.0) {
        return;
    }

    const qreal penWidth = 11.0;
    const QPointF center(width() / 2.0, height() / 2.0);
    const qreal radius = d / 2.0 - penWidth / 2.0;
    const QRectF ring(center.x() - radius, center.y() - radius, radius * 2.0, radius * 2.0);

    // Trilho de fundo
    QPen trackPen(theme_.color(QStringLiteral("track")), penWidth, Qt::SolidLine, Qt::RoundCap);
    p.setPen(trackPen);
    p.setBrush(Qt::NoBrush);
    p.drawArc(ring, 0, 360 * 16);

    const bool active = hasValue_ && isEnabled();
    if (active && value_ > 0.0) {
        QPen valuePen(theme_.color(QStringLiteral("accent")), penWidth, Qt::SolidLine, Qt::RoundCap);
        p.setPen(valuePen);
        const int span = qRound(-value_ * 3.6 * 16.0);
        p.drawArc(ring, 90 * 16, span);
    }

    const QFont baseFont = font();
    const qreal basePt = baseFont.pointSizeF() > 0 ? baseFont.pointSizeF() : 10.0;

    if (!active) {
        QFont dashFont = baseFont;
        dashFont.setPointSizeF(basePt * 1.8);
        p.setFont(dashFont);
        p.setPen(theme_.color(QStringLiteral("muted")));
        p.drawText(ring, Qt::AlignCenter, QStringLiteral("—"));
        return;
    }

    QFont numFont = baseFont;
    numFont.setPointSizeF(basePt * 2.0);
    numFont.setBold(true);

    QFont pctFont = baseFont;
    pctFont.setPointSizeF(basePt * 1.1);
    pctFont.setBold(true);

    const QString numText = QLocale().toString(value_, 'f', 1);
    const QString pctText = QStringLiteral("%");

    const QFontMetricsF numFm(numFont);
    const QFontMetricsF pctFm(pctFont);

    const qreal numWidth = numFm.horizontalAdvance(numText);
    const qreal pctWidth = pctFm.horizontalAdvance(pctText);
    const qreal gap = 1.5;
    const qreal totalWidth = numWidth + gap + pctWidth;

    const qreal startX = center.x() - totalWidth / 2.0;
    const qreal baselineY = center.y() + (numFm.ascent() - numFm.descent()) / 2.0;

    p.setPen(theme_.color(QStringLiteral("text")));
    p.setFont(numFont);
    p.drawText(QPointF(startX, baselineY), numText);

    p.setPen(theme_.color(QStringLiteral("muted")));
    p.setFont(pctFont);
    p.drawText(QPointF(startX + numWidth + gap, baselineY), pctText);
}

HeightBar::HeightBar(QWidget* parent)
    : QWidget(parent)
{
    setFixedHeight(8);
}

void HeightBar::setTheme(const GemTheme& theme)
{
    theme_ = theme;
    update();
}

void HeightBar::setValues(double crown, double girdle, double pavilion)
{
    crown_ = std::max(0.0, crown);
    girdle_ = std::max(0.0, girdle);
    pavilion_ = std::max(0.0, pavilion);
    update();
}

void HeightBar::clear()
{
    crown_ = 0.0;
    girdle_ = 0.0;
    pavilion_ = 0.0;
    update();
}

QSize HeightBar::sizeHint() const
{
    return QSize(200, 8);
}

void HeightBar::paintEvent(QPaintEvent* /*event*/)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    const QRectF bounds(0, 0, width(), height());
    const qreal radius = height() / 2.0;

    QPainterPath clipPath;
    clipPath.addRoundedRect(bounds, radius, radius);
    p.setClipPath(clipPath);

    const double sum = crown_ + girdle_ + pavilion_;
    if (sum <= 0.0 || !isEnabled()) {
        p.fillRect(bounds, theme_.color(QStringLiteral("track")));
        return;
    }

    struct Segment {
        double value;
        QColor color;
    };
    std::vector<Segment> active;
    if (crown_ > 0.0) {
        active.push_back({ crown_, QColor(QStringLiteral("#A79BFF")) });
    }
    if (girdle_ > 0.0) {
        active.push_back({ girdle_, QColor(QStringLiteral("#F5A524")) });
    }
    if (pavilion_ > 0.0) {
        active.push_back({ pavilion_, QColor(QStringLiteral("#5B4FC7")) });
    }

    const qreal gap = 2.0;
    const qreal minSeg = 3.0;
    const qreal avail = std::max(0.0, width() - gap * static_cast<qreal>(active.size() - 1));

    std::vector<qreal> widths(active.size(), 0.0);
    qreal remaining = avail;
    double remainingSum = sum;

    // Garante largura mínima de 3 px para segmentos muito finos (ex.: cintura)
    for (size_t i = 0; i < active.size(); ++i) {
        const qreal raw = avail * static_cast<qreal>(active[i].value / sum);
        if (raw < minSeg) {
            widths[i] = minSeg;
            remaining -= minSeg;
            remainingSum -= active[i].value;
        }
    }
    for (size_t i = 0; i < active.size(); ++i) {
        if (widths[i] == 0.0) {
            widths[i] = remainingSum > 0.0
                ? remaining * static_cast<qreal>(active[i].value / remainingSum)
                : 0.0;
        }
    }

    qreal x = 0.0;
    for (size_t i = 0; i < active.size(); ++i) {
        p.fillRect(QRectF(x, 0, widths[i], height()), active[i].color);
        x += widths[i] + gap;
    }
}

ModelCardDelegate::ModelCardDelegate(QObject* parent)
    : QStyledItemDelegate(parent)
{
}

void ModelCardDelegate::setTheme(const GemTheme& theme)
{
    theme_ = theme;
    icon_ = makeThemedIcon(QStringLiteral("gem"), theme_, 20);
}

QSize ModelCardDelegate::sizeHint(const QStyleOptionViewItem& option,
                                  const QModelIndex& /*index*/) const
{
    return QSize(option.rect.width(), 52);
}

void ModelCardDelegate::paint(QPainter* painter,
                              const QStyleOptionViewItem& option,
                              const QModelIndex& index) const
{
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing, true);

    const bool selected = option.state.testFlag(QStyle::State_Selected);
    const bool hovered = option.state.testFlag(QStyle::State_MouseOver);
    const bool enabled = option.state.testFlag(QStyle::State_Enabled);

    const QRectF cardRect = QRectF(option.rect).adjusted(1.0, 3.0, -1.0, -3.0);

    QColor fill = Qt::transparent;
    QColor border = theme_.color(QStringLiteral("border"));
    if (selected) {
        fill = theme_.color(QStringLiteral("soft"));
        border = theme_.color(QStringLiteral("strong"));
    } else if (hovered) {
        fill = theme_.color(QStringLiteral("hover"));
        border = theme_.color(QStringLiteral("border"));
    }

    painter->setBrush(fill);
    painter->setPen(QPen(border, 1.0));
    painter->drawRoundedRect(cardRect, 10.0, 10.0);

    const qreal boxSize = 34.0;
    const QRectF iconBox(cardRect.left() + 10.0,
                         cardRect.center().y() - boxSize / 2.0,
                         boxSize,
                         boxSize);
    painter->setBrush(theme_.color(QStringLiteral("field")));
    painter->setPen(Qt::NoPen);
    painter->drawRoundedRect(iconBox, 8.0, 8.0);

    const QIcon::Mode iconMode = !enabled ? QIcon::Disabled : QIcon::Normal;
    const QIcon::State iconState = selected ? QIcon::On : QIcon::Off;
    const QRect iconRect(qRound(iconBox.center().x() - 10.0),
                         qRound(iconBox.center().y() - 10.0),
                         20,
                         20);
    icon_.paint(painter, iconRect, Qt::AlignCenter, iconMode, iconState);

    QFont nameFont = option.font;
    nameFont.setBold(true);
    painter->setFont(nameFont);
    painter->setPen(enabled ? theme_.color(QStringLiteral("text"))
                            : theme_.color(QStringLiteral("muted")));

    const QRectF textRect(iconBox.right() + 12.0,
                          cardRect.top(),
                          std::max(0.0, cardRect.right() - iconBox.right() - 22.0),
                          cardRect.height());
    const QString text = painter->fontMetrics().elidedText(
        index.data(Qt::DisplayRole).toString(),
        Qt::ElideRight,
        qRound(textRect.width()));
    painter->drawText(textRect, Qt::AlignLeft | Qt::AlignVCenter, text);

    painter->restore();
}

OrientationGizmo::OrientationGizmo(QWidget* parent)
    : QWidget(parent)
{
    setFixedSize(80, 80);
    setMouseTracking(true);
    setAttribute(Qt::WA_Hover);
    setToolTip(tr("Orientação dos eixos"));
    setAccessibleName(tr("Orientação dos eixos"));
}

void OrientationGizmo::setTheme(const GemTheme& theme)
{
    theme_ = theme;
    update();
}

QSize OrientationGizmo::sizeHint() const
{
    return QSize(80, 80);
}

void OrientationGizmo::setOrientation(const QMatrix4x4& rotation)
{
    if (rotation == rot_) {
        return;
    }
    rot_ = rotation;
    update();
}

QVector<OrientationGizmo::Tip> OrientationGizmo::tips() const
{
    static const QVector3D dirs[6] = {
        QVector3D( 1.0f,  0.0f,  0.0f),
        QVector3D( 0.0f,  1.0f,  0.0f),
        QVector3D( 0.0f,  0.0f,  1.0f),
        QVector3D(-1.0f,  0.0f,  0.0f),
        QVector3D( 0.0f, -1.0f,  0.0f),
        QVector3D( 0.0f,  0.0f, -1.0f)
    };

    const QPointF c(width() / 2.0, height() / 2.0);
    const double R = width() / 2.0 - 2.0;
    const double L = R - 12.0;

    QVector<Tip> result;
    result.reserve(6);
    for (int i = 0; i < 6; ++i) {
        QVector3D v = rot_.mapVector(dirs[i]);
        if (!v.isNull()) {
            v.normalize();
        }
        result.append(Tip{
            i,
            c + QPointF(v.x(), -v.y()) * L,
            static_cast<double>(v.z()),
            i < 3
        });
    }

    std::stable_sort(result.begin(), result.end(), [](const Tip& a, const Tip& b) {
        return a.depth < b.depth;
    });
    return result;
}

int OrientationGizmo::hitTestTip(const QPointF& pos) const
{
    int bestId = -1;
    double bestDepth = -2.0;
    for (const Tip& t : tips()) {
        const double hitRadius = (t.positive ? 7.0 : 4.5) + 3.0;
        if (QLineF(pos, t.pos).length() <= hitRadius && t.depth >= bestDepth) {
            bestDepth = t.depth;
            bestId = t.id;
        }
    }
    return bestId;
}

void OrientationGizmo::paintEvent(QPaintEvent* /*event*/)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    if (!isEnabled()) {
        p.setOpacity(0.45);
    }

    const QPointF c(width() / 2.0, height() / 2.0);
    const double R = width() / 2.0 - 2.0;
    p.setPen(QPen(theme_.color(QStringLiteral("border")), 1.0));
    p.setBrush(theme_.color(QStringLiteral("overlay")));
    p.drawEllipse(c, R, R);

    static const QColor col[3] = {
        QColor(QStringLiteral("#FF7B8A")),
        QColor(QStringLiteral("#7EE2A8")),
        QColor(QStringLiteral("#7BB4FF"))
    };
    static const char* name[3] = { "X", "Y", "Z" };

    QFont labelFont = font();
    labelFont.setBold(true);
    labelFont.setPointSizeF(8.0);

    for (const Tip& t : tips()) {
        const int axis = t.id % 3;
        QColor k = col[axis];
        const double a = std::clamp(0.6 + 0.4 * (t.depth + 1.0) / 2.0, 0.6, 1.0);
        const bool hovered = isEnabled() && (t.id == hover_);

        if (t.positive) {
            k.setAlphaF(a);
            p.setPen(QPen(k, 2.0, Qt::SolidLine, Qt::RoundCap));
            p.drawLine(c, t.pos);
            if (hovered) {
                p.setPen(QPen(k, 1.5));
                p.setBrush(Qt::NoBrush);
                p.drawEllipse(t.pos, 8.5, 8.5);
            }
            p.setPen(Qt::NoPen);
            p.setBrush(k);
            p.drawEllipse(t.pos, 7.0, 7.0);
            p.setPen(QColor(QStringLiteral("#0F0F18")));
            p.setFont(labelFont);
            p.drawText(QRectF(t.pos.x() - 7.0, t.pos.y() - 7.0, 14.0, 14.0),
                       Qt::AlignCenter,
                       QLatin1String(name[axis]));
        } else {
            if (hovered) {
                QColor ring = k;
                ring.setAlphaF(a);
                p.setPen(QPen(ring, 1.5));
                p.setBrush(Qt::NoBrush);
                p.drawEllipse(t.pos, 6.0, 6.0);
            }
            k.setAlphaF(0.35 * a);
            p.setPen(Qt::NoPen);
            p.setBrush(k);
            p.drawEllipse(t.pos, 4.5, 4.5);
        }
    }
}

void OrientationGizmo::mouseMoveEvent(QMouseEvent* event)
{
    if (!isEnabled()) {
        if (hover_ != -1) {
            hover_ = -1;
            unsetCursor();
            update();
        }
        return;
    }

    const int hit = hitTestTip(event->position());
    if (hit != hover_) {
        hover_ = hit;
        if (hover_ >= 0) {
            setCursor(Qt::PointingHandCursor);
        } else {
            unsetCursor();
        }
        update();
    }
}

void OrientationGizmo::mousePressEvent(QMouseEvent* event)
{
    if (!isEnabled() || event->button() != Qt::LeftButton) {
        QWidget::mousePressEvent(event);
        return;
    }

    const int hit = hitTestTip(event->position());
    if (hit >= 0) {
        emit axisActivated(static_cast<Axis>(hit % 3), hit < 3);
        event->accept();
        return;
    }
    QWidget::mousePressEvent(event);
}

void OrientationGizmo::leaveEvent(QEvent* /*event*/)
{
    if (hover_ != -1) {
        hover_ = -1;
        unsetCursor();
        update();
    }
}

void OrientationGizmo::changeEvent(QEvent* event)
{
    if (event->type() == QEvent::EnabledChange && !isEnabled()) {
        hover_ = -1;
        unsetCursor();
        update();
    }
    QWidget::changeEvent(event);
}
