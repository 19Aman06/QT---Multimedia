#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    player = new QMediaPlayer(this);
    vw = new QVideoWidget(this);
    audioOutput = new QAudioOutput(this);
    player->setAudioOutput(audioOutput);
    player->setVideoOutput(vw);
    //this->setCentralWidget(vw);
    slider = new QSlider(this);
    bar = new QProgressBar(this);

    slider->setOrientation(Qt::Horizontal);

    ui->horizontalSlider->setMinimum(0);
    ui->horizontalSlider->setMaximum(100);
    ui->horizontalSlider->setValue(30);
    audioOutput->setVolume(ui->horizontalSlider->value() / 100.0);

    ui->statusbar->addPermanentWidget(slider);
    ui->statusbar->addPermanentWidget(bar);
    ui->statusbar->addPermanentWidget(ui->horizontalSlider);


    connect(player,QMediaPlayer::durationChanged,slider,&QSlider::setMaximum);
    connect(player,QMediaPlayer::positionChanged,slider,&QSlider::setValue);
    connect(slider,QSlider::sliderMoved,player,&QMediaPlayer::setPosition);

    connect(player,QMediaPlayer::durationChanged,bar,&QProgressBar::setMaximum);
    connect(player,QMediaPlayer::positionChanged,bar,&QProgressBar::setValue);
    connect(ui->horizontalSlider, &QSlider::valueChanged,
            this, &MainWindow::on_horizontalSlider_valueChanged);


}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_actionFolder_triggered()
{
    QString filename = QFileDialog::getOpenFileName(this,"Open a File","","Video File(*.*)");
    on_actionStop_triggered();

    player->setSource(QUrl::fromLocalFile(filename));
    on_actionPlay_triggered();

}


void MainWindow::on_actionPlay_triggered()
{
    player->play();
    ui->statusbar->showMessage("Playing");

}


void MainWindow::on_actionPause_triggered()
{
    player->pause();
    ui->statusbar->showMessage("Paused...");

}


void MainWindow::on_actionStop_triggered()
{
    player->stop();
    ui->statusbar->showMessage("Stop");

}


void MainWindow::on_horizontalSlider_valueChanged(int value)
{
    audioOutput->setVolume(value / 100.0);
    ui->statusbar->showMessage(QString("Volume: %1%").arg(value));
}



void MainWindow::on_pushButton_clicked()
{
    if(is_Mute == false)
    {
        is_Mute = true;
        ui->pushButton->setIcon(style()->standardIcon(QStyle::SP_MediaVolumeMuted));
        audioOutput->setMuted(true);
    }
    else
    {
        is_Mute = true;
        ui->pushButton->setIcon(style()->standardIcon(QStyle::SP_MediaVolume));
        audioOutput->setMuted(false);
    }
}

