#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    image_manager = new ImageManager(this);

    connect(ui->action_from_file, SIGNAL(triggered()), this, SLOT(readImage()));
    connect(ui->action_from_directory, SIGNAL(triggered()), this, SLOT(readDirectory()));
    connect(ui->action_export_Data, SIGNAL(triggered()), this, SLOT(exportData()));
    connect(ui->btn_analyse, SIGNAL(clicked()), this, SLOT(analyse()));
    connect(ui->btn_analyse_all, SIGNAL(clicked()), this, SLOT(analyseAll()));
    connect(image_manager, SIGNAL(analysisComplete()), this, SLOT(analysisComplete()));
    connect(image_manager, SIGNAL(Log(QString)), this, SLOT(Log(QString)));
    connect(ui->cb_image_select, SIGNAL(currentIndexChanged(int)), this, SLOT(updateAllShowComponent()));
    connect(ui->cb_type_select, SIGNAL(currentIndexChanged(int)), this, SLOT(updateAllShowComponent()));

    connect(ui->cb_mask_body, SIGNAL(stateChanged(int)), this, SLOT(updateAllShowComponent()));
    connect(ui->cb_mask_leaf, SIGNAL(stateChanged(int)), this, SLOT(updateAllShowComponent()));
    connect(ui->cb_mask_stalk, SIGNAL(stateChanged(int)), this, SLOT(updateAllShowComponent()));

    connect(ui->btn_set_scale, SIGNAL(clicked()), this, SLOT(setScale()));
    connect(ui->widget_dst, SIGNAL(setScaleComplete()), this, SLOT(updateAllShowComponent()));
}

void MainWindow::setScale()
{
    ui->widget_dst->setScale();
}

void MainWindow::Log(QString info)
{
    if(log_buffer.length() > 50){
        log_buffer.pop_front();
    }
    log_buffer.push_back("[" + QTime::currentTime().toString() + "]" + info);
    ui->edit_log->clear();
    for(int i=0;i<log_buffer.length();i++)
    {
        ui->edit_log->append(log_buffer[i]);
    }
}

void MainWindow::updateAllShowComponent()
{
    updateImageInfo(image_manager, ui->cb_image_select->currentIndex());
    updateDisplayWidget(image_manager, ui->cb_image_select->currentIndex());
}

void MainWindow::updateImageInfo(ImageManager *image_manager, int image_idx)
{
    if(image_idx == -1) return;
    Image* current_image = image_manager->getImage(image_idx);
    QString image_name = current_image->getName();
    QString image_path = current_image->getPath();
    double body_length = current_image->getBodyLength();
    double stalk_length = current_image->getStalkLength();
    QVector<double> leave_length = current_image->getLeaveLength();
    ui->edit_image_info->clear();
    ui->edit_image_info->append("image name: " + image_name + "\n");
    ui->edit_image_info->append("image path: " + image_path + "\n");
    ui->edit_image_info->append("eggplatn body length: " + QString::number(body_length) + "cm\n");
    ui->edit_image_info->append("eggplatn stalk length: " + QString::number(stalk_length) + "cm\n");
    ui->edit_image_info->append("eggplatn leave length: ");
    for(int i=0;i<leave_length.size();i++)
    {
        ui->edit_image_info->append(QString::number(leave_length[i]) + "cm ");
    }
    ui->edit_image_info->append("\n");
}

void MainWindow::analysisComplete()
{
    updateAllShowComponent();
}

void MainWindow::analyse()
{
    image_manager->analyseImage(ui->cb_image_select->currentIndex());
}

void MainWindow::analyseAll()
{
    image_manager->analyseImage(-2);
}

void MainWindow::updateComboBox(ImageManager *image_manager)
{
    ui->cb_image_select->clear();
    ui->cb_image_select->addItems(image_manager->getImageNameList());
    ui->cb_image_select->setCurrentIndex(ui->cb_image_select->count()-1);
    qDebug() << "the comboBox updates.";
}

void MainWindow::updateDisplayWidget(ImageManager *image_manager, int image_idx)
{
    if(image_idx == -1) return;
    Image* image = image_manager->getImage(image_idx);

    if(image->isAnalysed())
    {
        bool mask_state[4] = {false, ui->cb_mask_body->isChecked(), ui->cb_mask_leaf->isChecked(), ui->cb_mask_stalk->isChecked()};
        mask_state[0] = !(mask_state[1] | mask_state[2] | mask_state[3]);
        ui->widget_dst->setImage(image_manager->getImage(image_idx), mask_state, OpencvUtils::ImageDisplayType(ui->cb_type_select->currentIndex()));
    }else{
        bool mask_state[4] = {true, false, false, false};
        ui->widget_dst->setImage(image_manager->getImage(image_idx), mask_state, OpencvUtils::Origin);
    }

    qDebug() << "displayWidgets update.";
}

void MainWindow::readImage()
{
    Log("reading image...");


    QString image_path = QFileDialog::getOpenFileName(this, "choose image", "", "Image Files(*.jpg *.png)");
    if(image_path.isEmpty()) return;
    qDebug() << "readImage: " + image_path;
    image_manager->addImage(image_path);
    updateComboBox(image_manager);


    Log("read completed!");
}

void MainWindow::readDirectory()
{
    Log("reading images...");


    QString dir_path = QFileDialog::getExistingDirectory(this, "choose src Directory", "/");
    QStringList image_paths = EMUtils::getFilesFromDir(dir_path);
    if(image_paths.isEmpty()) return;
    for(int i=0;i<image_paths.length();i++){
        image_manager->addImage(dir_path + "/" + image_paths[i]);
    }
    updateComboBox(image_manager);
    qDebug() << "readDirectory(): " + dir_path;


    Log("read completed!");
}

void MainWindow::exportData()
{
    Log("exporting data...");


    QString file_path = QFileDialog::getSaveFileName(this,tr("choose file"),"",tr("CSV File(*.csv)"));
    if(file_path.isEmpty()) return;
    QFile file;
    file.setFileName(file_path);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
       qDebug()<<"open file fail";
       return;
    }
    QTextStream out(&file);
    out << tr("Image Name,Body Length,Stalk Length,Leave Length\n");
    QVector<Image*> images = this->image_manager->getImages();
    for(int i=0;i<images.size();i++)
    {
        out << images[i]->getName() << ',' <<
                  images[i]->getBodyLength() << ',' <<
                  images[i]->getStalkLength() << ',';
        QVector<double> leave_length = images[i]->getLeaveLength();
        for(int j=0;j<leave_length.size();j++)
        {
            out << leave_length[j] << " ";
        }
        out << "\n";
    }
    file.close();


    Log("export completed!");
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    updateAllShowComponent();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::test()
{
//    Image* test_image = new Image("G:\\Eggplant\\data_eggplant\\train\\mask\\28.jpg", this);
//    cv::Mat img_src = test_image->getSrcImage();
//    cv::split(img_src, test_image->getDstRGB());
//    cv::Mat img_r = test_image->getDstRGB()[2];
//    QImage qimg_src((uchar *)img_r.data,img_r.cols,img_r.rows,img_r.cols * 1,QImage::Format_Grayscale8);
//    float scale_ratio = GPCUtils::imageWidgetAdaptation(ui->widget_src, &qimg_src);
//    ui->label_src->resize(qimg_src.width() * scale_ratio, qimg_src.height() * scale_ratio);
//    ui->label_src->setPixmap(QPixmap::fromImage(qimg_src));
//    ui->label_src->move(GPCUtils::Centralization(ui->widget_src->size(), ui->label_src->size()));
}

