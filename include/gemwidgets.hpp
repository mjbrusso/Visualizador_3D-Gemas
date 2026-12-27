#pragma once

#include <QColor>
#include <QHash>
#include <QIcon>
#include <QMatrix4x4>
#include <QPointF>
#include <QString>
#include <QStyledItemDelegate>
#include <QVector>
#include <QWidget>

struct GemTheme {
    QHash<QString, QColor> colors;

    QColor color(const QString& key) const;
    static GemTheme fromQss(const QString& qss);
};

QIcon makeThemedIcon(const QString& name, const GemTheme& theme, int size = 24);

class YieldGauge : public QWidget {
    Q_OBJECT

public:
    explicit YieldGauge(QWidget* parent = nullptr);

    void setTheme(const GemTheme& theme);
    void setValue(double percent);
    void clear();

    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    GemTheme theme_;
    double value_ = 0.0;
    bool hasValue_ = false;
};

class HeightBar : public QWidget {
    Q_OBJECT

public:
    explicit HeightBar(QWidget* parent = nullptr);

    void setTheme(const GemTheme& theme);
    void setValues(double crown, double girdle, double pavilion);
    void clear();

    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    GemTheme theme_;
    double crown_ = 0.0;
    double girdle_ = 0.0;
    double pavilion_ = 0.0;
};

class ModelCardDelegate : public QStyledItemDelegate {
    Q_OBJECT

public:
    explicit ModelCardDelegate(QObject* parent = nullptr);

    void setTheme(const GemTheme& theme);

    QSize sizeHint(const QStyleOptionViewItem& option,
                   const QModelIndex& index) const override;
    void paint(QPainter* painter,
               const QStyleOptionViewItem& option,
               const QModelIndex& index) const override;

private:
    GemTheme theme_;
    QIcon icon_;
};

class OrientationGizmo : public QWidget {
    Q_OBJECT

public:
    enum Axis { X, Y, Z };

    explicit OrientationGizmo(QWidget* parent = nullptr);

    void setTheme(const GemTheme& theme);
    QSize sizeHint() const override;

public slots:
    void setOrientation(const QMatrix4x4& rotation);

signals:
    void axisActivated(OrientationGizmo::Axis axis, bool positive);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void leaveEvent(QEvent* event) override;
    void changeEvent(QEvent* event) override;

private:
    struct Tip {
        int id;
        QPointF pos;
        double depth;
        bool positive;
    };

    QVector<Tip> tips() const;
    int hitTestTip(const QPointF& pos) const;

    GemTheme theme_;
    QMatrix4x4 rot_;
    int hover_ = -1;
};
