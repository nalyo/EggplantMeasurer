#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QWindowStateChangeEvent>
#include <QFileDialog>
#include <Image/imagemanager.h>
#include <QQueue>


QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void test();//测试接口

private:
    Ui::MainWindow *ui;
    ImageManager* image_manager;//图片管理器
    QQueue<QString> log_buffer;//日志缓存

    void updateComboBox(ImageManager*);//更新图片选择栏
    void updateImageInfo(ImageManager*, int);//更新图像信息
    void updateDisplayWidget(ImageManager*, int);//更新显示窗口
    void resizeEvent(QResizeEvent* event)override;//窗口大小变化事件


private slots:
    void readImage();
    void readDirectory();
    void exportData();
    void analyse();
    void analyseAll();
    void analysisComplete();
    void Log(QString);
    void updateAllShowComponent();//更新所有组件
    void setScale();
};
#endif // MAINWINDOW_H
