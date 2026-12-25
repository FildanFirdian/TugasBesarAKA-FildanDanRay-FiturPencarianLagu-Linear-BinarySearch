#ifndef RUNTIMECHART_H
#define RUNTIMECHART_H

#include <QVector>
#include <QString>
#include <QWidget>
#include <QPaintEvent>

struct RuntimePoint {
    int datasetSize = 0;
    double linearUs = 0.0;
    double binaryUs = 0.0;
};

class RuntimeChart : public QWidget {
public:
    explicit RuntimeChart(QWidget *parent = nullptr);

    void setPoints(const QVector<RuntimePoint> &points,
                   const QString &scenario);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QVector<RuntimePoint> points_;
    QString scenario_ = "Average Case";
};

#endif
