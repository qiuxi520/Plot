#include "plotdemo.h"
#include "ui_plotdemo.h"
#include <QDebug>

plotdemo::plotdemo(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::plotdemo)
{
    ui->setupUi(this);

    // 初始化定时器
    dataTimer = new QTimer(this);
    connect(dataTimer, &QTimer::timeout, this, &plotdemo::realtimeDataSlot);
    dataTimer->start(Timer_out);

    PlotInit();

    ui->horizontalSlider->setRange(-20, 20);          // 设置范围 -20 到 20
    ui->horizontalSlider->setValue(0);                // 设置初始值
    ui->horizontalSlider->setTickPosition(QSlider::TicksBothSides); // 两侧显示刻度
    ui->horizontalSlider->setTickInterval(1);         // 刻度间隔
    ui->horizontalSlider->setSingleStep(1);           // 单步变化量

    // 连接图例点击信号
    connect(ui->widget_Plot, &QCustomPlot::legendClick, this, &plotdemo::onLegendClick);
    connect(ui->widget_Plot, &QCustomPlot::legendDoubleClick, this, &plotdemo::onLegendDoubleClick);
}

plotdemo::~plotdemo()
{
    delete ui;
}

// 简化的图例点击槽函数
void plotdemo::onLegendClick(QCPLegend *legend, QCPAbstractLegendItem *item, QMouseEvent *event)
{
    Q_UNUSED(legend);
    Q_UNUSED(event);

    // 使用 dynamic_cast 来安全转换类型
    if (QCPPlottableLegendItem *plottableItem = dynamic_cast<QCPPlottableLegendItem*>(item)) {
        if (plottableItem->plottable()) {
            // 直接切换该图例对应曲线的可见性
            bool visible = plottableItem->plottable()->visible();
            plottableItem->plottable()->setVisible(!visible);

            // 可选：改变图例文本颜色以示区别
            plottableItem->setTextColor(visible ? Qt::gray : Qt::black);

            ui->widget_Plot->replot();
        }
    }
}

void plotdemo::onLegendDoubleClick(QCPLegend *legend, QCPAbstractLegendItem *item, QMouseEvent *event)
{
    Q_UNUSED(legend);
    Q_UNUSED(event);

    if (QCPPlottableLegendItem *plottableItem = dynamic_cast<QCPPlottableLegendItem*>(item)) {
        if (plottableItem->plottable()) {
            QString itemText = plottableItem->plottable()->name();
            qDebug() << "双击图例:" << itemText;

            // 这里可以添加双击后的操作，比如弹出样式设置对话框等
        }
    }
}

void plotdemo::PlotInit()//图像初始化
{
    // 清除所有现有图形
    ui->widget_Plot->clearGraphs();

    // 添加第一条曲线（红色实线）
    ui->widget_Plot->addGraph();
    ui->widget_Plot->graph(0)->setPen(QPen(QColor(255, 0, 0), 2)); // 红色，线宽2
    ui->widget_Plot->graph(0)->setName("滑块数值");

    // 添加第二条曲线（蓝色圆点）
    ui->widget_Plot->addGraph();
    ui->widget_Plot->graph(1)->setPen(QPen(QColor(0, 0, 255))); // 蓝色
    ui->widget_Plot->graph(1)->setLineStyle(QCPGraph::lsNone); // 无连线
    ui->widget_Plot->graph(1)->setScatterStyle(QCPScatterStyle::ssCircle); // 圆点
    ui->widget_Plot->graph(1)->setName("参考数值");

    // 清除数据
    ui->widget_Plot->graph(0)->data()->clear();
    ui->widget_Plot->graph(1)->data()->clear();

    // 设置坐标轴标签
    ui->widget_Plot->xAxis->setLabel("时间/s");
    ui->widget_Plot->yAxis->setLabel("数值");

    // 设置坐标轴范围
    ui->widget_Plot->xAxis->setRange(0, 100);
    ui->widget_Plot->yAxis->setRange(-30, 30);

    // 启用图例显示
    ui->widget_Plot->legend->setVisible(true);

    // 设置图例样式
    ui->widget_Plot->legend->setBrush(QBrush(QColor(255, 255, 255, 200))); // 半透明背景
    ui->widget_Plot->axisRect()->insetLayout()->setInsetAlignment(0, Qt::AlignTop | Qt::AlignRight); // 右上角
    ui->widget_Plot->legend->setBorderPen(QPen(Qt::black));

    // 设置图例字体
    QFont legendFont = font();
    legendFont.setPointSize(9);
    ui->widget_Plot->legend->setFont(legendFont);

    // 启用交互功能
    ui->widget_Plot->setInteractions(
        QCP::iRangeDrag |    // 启用拖动
        QCP::iRangeZoom |    // 启用缩放
        QCP::iSelectPlottables |  // 允许选择图形
        QCP::iSelectAxes |        // 允许选择坐标轴
        QCP::iSelectLegend        // 允许选择图例
        );

    // 设置缩放和拖动的具体方向
    // ui->widget_Plot->axisRect()->setRangeZoom(Qt::Horizontal | Qt::Vertical);
    // ui->widget_Plot->axisRect()->setRangeDrag(Qt::Horizontal | Qt::Vertical);

    // 设置缩放因子
    // ui->widget_Plot->axisRect()->setRangeZoomFactor(0.9);

    // 拖动时禁用抗锯齿以提高性能
    ui->widget_Plot->setNoAntialiasingOnDrag(true);
}

void plotdemo::RefreshPlot()//画图函数
{
    double currentTime = PlotIdx * (Timer_out / 1000.0);

    // 添加数据到第一条曲线（滑块数值）
    ui->widget_Plot->graph(0)->addData(currentTime, Slider_value);

    // 添加数据到第二条曲线（固定参考值5）
    ui->widget_Plot->graph(1)->addData(currentTime, 5);

    // 如果时间超过100秒，移除旧数据以保持图表整洁
    // if (currentTime > 100) {
    //     ui->widget_Plot->graph(0)->data()->removeBefore(currentTime - 100);
    //     ui->widget_Plot->graph(1)->data()->removeBefore(currentTime - 100);
    //     ui->widget_Plot->xAxis->setRange(currentTime - 100, currentTime);
    // } else {
    //     ui->widget_Plot->xAxis->setRange(0, 100);
    // }

    PlotIdx++;
    ui->widget_Plot->replot();
}

// 实时数据更新槽函数
void plotdemo::realtimeDataSlot()
{
    RefreshPlot();
}

void plotdemo::on_horizontalSlider_valueChanged(int value)
{
    Slider_value = value;
    // 可选：实时更新滑块数值显示
    // ui->widget_Plot->graph(0)->setName(QString("滑块数值: %1").arg(value));
}
