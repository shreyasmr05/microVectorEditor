#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "canvasview.h"
#include <QGraphicsScene>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    QGraphicsScene* scene = new QGraphicsScene(this);
    scene->setSceneRect(0, 0, 1470, 956);
    ui->graphicsView->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    ui->graphicsView->setScene(scene);

    connect(ui->sliderScale, &QSlider::sliderReleased, this, &MainWindow::on_sliderReleased);

    connect(ui->sliderRadius, &QSlider::valueChanged, this, &MainWindow::on_sliderRadius_valueChanged);

    ui->sliderStroke->setRange(1, 200);
    ui->sliderStroke->setValue(100);

    connect(ui->btnFillRed,    &QPushButton::clicked, [this](){ setFillColor(Qt::red); });
    connect(ui->btnFillYellow, &QPushButton::clicked, [this](){ setFillColor(Qt::yellow); });
    connect(ui->btnFillBlue,   &QPushButton::clicked, [this](){ setFillColor(Qt::blue); });
    connect(ui->btnFillGreen,  &QPushButton::clicked, [this](){ setFillColor(Qt::green); });
    connect(ui->btnFillDefault,   &QPushButton::clicked, [this](){ setFillColor(Qt::transparent); });

    connect(ui->btnStrokeRed,    &QPushButton::clicked, [this](){ setStrokeColor(Qt::red); });
    connect(ui->btnStrokeYellow, &QPushButton::clicked, [this](){ setStrokeColor(Qt::yellow); });
    connect(ui->btnStrokeBlue,   &QPushButton::clicked, [this](){ setStrokeColor(Qt::blue); });
    connect(ui->btnStrokeGreen,  &QPushButton::clicked, [this](){ setStrokeColor(Qt::green); });
    connect(ui->btnStrokeDefault,  &QPushButton::clicked, [this](){ setStrokeColor(theme); });

    canvasview* view = qobject_cast<canvasview*>(ui->graphicsView);
    if (view) {
        connect(view, &canvasview::mousePressed, this, &MainWindow::handleMousePress);
        connect(view, &canvasview::mouseDragged, this, &MainWindow::handleMouseDrag);
        connect(view, &canvasview::mouseReleased, this, &MainWindow::handleMouseRelease);
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_btnToggleStroke_clicked()
{
    if(theme == Qt::black){
        theme = Qt::white;
        ui->btnToggleStroke->setStyleSheet("background-color: black");
        ui->btnStrokeDefault->setStyleSheet("background-color: white");
        ui->btnFillDefault->setStyleSheet("background-color: black");
    }else{
        theme = Qt::black;
        ui->btnToggleStroke->setStyleSheet("background-color: white");
        ui->btnStrokeDefault->setStyleSheet("background-color: black");
        ui->btnFillDefault->setStyleSheet("background-color: white");
    }
}


