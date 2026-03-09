#include "mainwindow.h"
#include <QScreen>  // ✅ Qt 6 新方式
#include <QGuiApplication>  // 用于 QGuiApplication::screens()
#include <QMouseEvent>
#include <QHBoxLayout>
#include <QState>
#include <QSignalTransition>
#include <QEasingCurve>
#include <QApplication>
#include <stdlib.h>

MainWindow *MainWindow::instance = NULL;
pthread_once_t MainWindow::initOnce = 0;


MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent),
    center(new CenterWidget),
    closeOpacityAnimation (new QPropertyAnimation(this, "windowOpacity")),
    closemoveAnimation(new QPropertyAnimation(this, "geometry")),
    Tray(new QSystemTrayIcon(this))
{

   atexit(&MainWindow::deleteSth);
   setWindowFlags(Qt::FramelessWindowHint);
    setAutoFillBackground(true);
    
    InitUi();
    InitConnect();
    InitAnimation();

    //atexit(&MainWindow::deleteSth);
}

MainWindow::~MainWindow()
{
    delete center;
    delete  closeOpacityAnimation;
     delete closemoveAnimation;
     delete Tray;

    delete closeMachine;
    //delete start;
    //delete end;
    //delete tran ;
    delete moveMachine ;
    //delete moveStart;
    //delete moveEnd  ;
    //delete moveTran;
}

void MainWindow::unFix()
{
    setMaximumSize(65535, 65535);
    setMinimumSize(0, 0);
}


void MainWindow::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton){
         windowPos = this->pos();
         mousePos = event->globalPos();
         isMousePress = true;
    }
}

void MainWindow::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
        isMousePress = false;
}

void MainWindow::mouseMoveEvent(QMouseEvent *event)
{
    if (isMousePress == true){
        move(windowPos + (event->globalPos() - mousePos));
    }
}


void MainWindow::InitUi()
{
    setObjectName("Window");
    //setStyleSheet("MainWindow{background-image:url(:/background/background_mainwnd.jpg) ;}");

    setWindowTitle(tr("360安全卫士"));
    setWindowIcon(QIcon(":/background/360logo.png"));

    Tray->setIcon(QIcon(":/background/360logo.png"));
    Tray->setToolTip("a trayicon example");//设置提示语
    Tray->show();

    setCentralWidget(&(*center));

    this->setFixedSize(900, 600);
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect rect = screen->geometry();
    move(rect.width() / 4, rect.height() / 4);
    setWindowIcon(QIcon(":/background/360logo.ico"));
    WindowGeometry = geometry();
}


void MainWindow::InitConnect()
{
    closeOpacityAnimation->setDuration(1300);
    closemoveAnimation->setDuration(1300);
    closeOpacityAnimation->setEasingCurve(QEasingCurve::OutQuad);
    closemoveAnimation->setEasingCurve(QEasingCurve::OutQuad);

    connect(&(*closeOpacityAnimation), SIGNAL(finished()), this, SLOT(close()));
    connect(&(*center), SIGNAL(closeBtnClicked()), this, SLOT(unFix()));

}

void MainWindow::InitAnimation()
{
    // 关闭动画 - 透明度
    closeOpacityAnimation->setDuration(1300);
    closeOpacityAnimation->setStartValue(1.0);
    closeOpacityAnimation->setEndValue(0.0);
    closeOpacityAnimation->setEasingCurve(QEasingCurve::OutQuad);

    connect(closeOpacityAnimation, &QPropertyAnimation::finished, this, &QWidget::close);

    // 关闭动画 - 几何变化（缩小到角落）
    closemoveAnimation->setDuration(1300);
    closemoveAnimation->setEasingCurve(QEasingCurve::OutQuad);
    // 注意：需要在动画开始前设置 startValue，因为 geometry() 会变化

    // 连接信号 - 点击关闭按钮时启动动画
    connect(center, &CenterWidget::closeBtnClicked, this, [this]() {
        // 设置几何动画的起止值（必须在动画启动前设置）
        QRect startGeo = geometry();
        QRect endGeo(startGeo.x() / 8, startGeo.y() / 8,
                     startGeo.width() / 8, startGeo.height() / 8);

        closemoveAnimation->setStartValue(startGeo);
        closemoveAnimation->setEndValue(endGeo);

        // 启动两个动画
        closeOpacityAnimation->start();
        closemoveAnimation->start();
    });
}
