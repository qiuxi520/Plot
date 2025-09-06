#ifndef PLOTDEMO_H
#define PLOTDEMO_H

#include <QWidget>
#include "ui_plotdemo.h"
#include "bdaqctrl.h"
#include "qcustomplot.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class plotdemo;
}
QT_END_NAMESPACE

class plotdemo : public QWidget
{
    Q_OBJECT

public:

    QTimer *dataTimer;
    int Timer_out=10;
    int PlotIdx=0;

    int Slider_value=0;


    plotdemo(QWidget *parent = nullptr);
    ~plotdemo();

    void PlotInit();
    void RefreshPlot();
public slots:
    void realtimeDataSlot();
    void onLegendClick(QCPLegend *legend, QCPAbstractLegendItem *item, QMouseEvent *event);
    void onLegendDoubleClick(QCPLegend *legend, QCPAbstractLegendItem *item, QMouseEvent *event);
private slots:
    void on_horizontalSlider_valueChanged(int value);

private:
    Ui::plotdemo *ui;
};
#endif // PLOTDEMO_H
