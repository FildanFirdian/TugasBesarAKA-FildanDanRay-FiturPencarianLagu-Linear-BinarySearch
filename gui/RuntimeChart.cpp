#include "RuntimeChart.h"

#include <QPainter>
#include <QPaintEvent>
#include <QFont>
#include <QPen>
#include <QBrush>
#include <QPolygonF>
#include <algorithm>

RuntimeChart::RuntimeChart(QWidget *parent)
    : QWidget(parent) {
    setMinimumHeight(300);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}

void RuntimeChart::setPoints(const QVector<RuntimePoint> &points,
                             const QString &scenario) {
    points_ = points;
    scenario_ = scenario;
    update();
}

void RuntimeChart::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.fillRect(rect(), QColor("#ffffff"));

    painter.setPen(QColor("#172033"));
    QFont titleFont = painter.font();
    titleFont.setPointSize(12);
    titleFont.setBold(true);
    painter.setFont(titleFont);
    painter.drawText(QRect(20, 12, width() - 40, 26),
                     Qt::AlignLeft | Qt::AlignVCenter,
                     "Running Time - " + scenario_);

    if (points_.isEmpty()) {
        painter.setPen(QColor("#778197"));
        QFont emptyFont = painter.font();
        emptyFont.setPointSize(10);
        emptyFont.setBold(false);
        painter.setFont(emptyFont);
        painter.drawText(rect(), Qt::AlignCenter,
                         "Jalankan benchmark untuk menampilkan grafik.");
        return;
    }

    const int left = 84;
    const int right = 28;
    const int top = 54;
    const int bottom = 78;

    QRectF plot(left, top,
                qMax(100, width() - left - right),
                qMax(100, height() - top - bottom));

    double maximum = 0.0;
    for (const RuntimePoint &point : points_) {
        maximum = qMax(maximum, point.linearUs);
        maximum = qMax(maximum, point.binaryUs);
    }
    if (maximum <= 0.0) maximum = 1.0;
    maximum *= 1.15;

    QFont axisFont = painter.font();
    axisFont.setPointSize(8);
    axisFont.setBold(false);
    painter.setFont(axisFont);

    for (int i = 0; i <= 5; ++i) {
        const double value = maximum * i / 5.0;
        const double y = plot.bottom() - (value / maximum) * plot.height();

        painter.setPen(QPen(QColor("#e8edf3"), 1));
        painter.drawLine(QPointF(plot.left(), y), QPointF(plot.right(), y));

        painter.setPen(QColor("#657086"));
        painter.drawText(QRectF(24, y - 9, left - 32, 18),
                         Qt::AlignRight | Qt::AlignVCenter,
                         QString::number(value, 'f', 2));
    }

    painter.save();
    painter.translate(16, plot.center().y());
    painter.rotate(-90);
    QFont unitFont = axisFont;
    unitFont.setPointSize(9);
    painter.setFont(unitFont);
    painter.setPen(QColor("#657086"));
    painter.drawText(QRectF(-70, -10, 140, 20),
                     Qt::AlignCenter,
                     "Waktu (µs)");
    painter.restore();

    painter.setPen(QPen(QColor("#8792a5"), 1.2));
    painter.drawLine(plot.bottomLeft(), plot.topLeft());
    painter.drawLine(plot.bottomLeft(), plot.bottomRight());

    auto xFor = [&](int index) -> double {
        if (points_.size() == 1) return plot.center().x();
        return plot.left() +
               static_cast<double>(index) * plot.width() /
               static_cast<double>(points_.size() - 1);
    };

    auto yFor = [&](double value) -> double {
        return plot.bottom() - (value / maximum) * plot.height();
    };

    QPolygonF linearLine;
    QPolygonF binaryLine;

    painter.setFont(axisFont);
    for (int i = 0; i < points_.size(); ++i) {
        linearLine << QPointF(xFor(i), yFor(points_[i].linearUs));
        binaryLine << QPointF(xFor(i), yFor(points_[i].binaryUs));

        // Label angka sumbu X
        painter.setPen(QColor("#657086"));
        painter.drawText(QRectF(xFor(i) - 42, plot.bottom() + 8, 84, 18),
                         Qt::AlignHCenter | Qt::AlignTop,
                         QString::number(points_[i].datasetSize));
    }

    const QColor linearColor("#2563eb");
    const QColor binaryColor("#0ea5e9");

    painter.setPen(QPen(linearColor, 2.5));
    painter.drawPolyline(linearLine);
    painter.setPen(QPen(QColor("#ffffff"), 1.5));
    painter.setBrush(linearColor);
    for (const QPointF &point : linearLine) {
        painter.drawEllipse(point, 4.5, 4.5);
    }

    painter.setPen(QPen(binaryColor, 2.5));
    painter.drawPolyline(binaryLine);
    painter.setPen(QPen(QColor("#ffffff"), 1.5));
    painter.setBrush(binaryColor);
    for (const QPointF &point : binaryLine) {
        painter.drawEllipse(point, 4.5, 4.5);
    }

    painter.setPen(QColor("#657086"));
    painter.setFont(unitFont);
    painter.drawText(QRectF(plot.left(), plot.bottom() + 28,
                            plot.width(), 18),
                     Qt::AlignHCenter | Qt::AlignVCenter,
                     "Ukuran dataset (jumlah lagu)");

    const int legendY = height() - 14;
    const int centerX = static_cast<int>(plot.center().x());

    painter.setPen(QPen(linearColor, 3));
    painter.drawLine(centerX - 115, legendY - 4,
                     centerX - 88, legendY - 4);
    painter.setPen(QColor("#344054"));
    painter.drawText(centerX - 82, legendY, "Linear Search");

    painter.setPen(QPen(binaryColor, 3));
    painter.drawLine(centerX + 25, legendY - 4,
                     centerX + 52, legendY - 4);
    painter.setPen(QColor("#344054"));
    painter.drawText(centerX + 58, legendY, "Binary Search");
}