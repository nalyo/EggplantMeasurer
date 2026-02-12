#include "imagemanager.h"

ImageManager::ImageManager(QObject *parent) : QObject(parent)
{
    module = torch::jit::load(QCoreApplication::applicationDirPath().toStdString() + "/Traced_UnetPlusPlus_3_8.pt");
    analysis_thread = new AnalysisThread(&module, &images, this);
    connect(analysis_thread, SIGNAL(analysisComplete()), this, SLOT(threadAnalysisComplete()));
}

void ImageManager::runThread()
{
    if(analysis_thread->isRunning()) return;
    if(analysis_stack.empty())
    {
        emit Log("analysis completed!");
        return;
    }
    analysis_thread->setAnalysisIdx(analysis_stack.top());
    analysis_thread->start();
}

bool ImageManager::analyseImage(int idx)
{
    if(idx == -1)
        return false;
    if(idx == -2){
        for(int i=images.length()-1;i>=0;i--)
        {
            if(!images[i]->isAnalysed())
                analysis_stack.push(i);
        }
    }else{
        if(!images[idx]->isAnalysed())
            analysis_stack.push(idx);
    }


    emit Log("analysing image...");


    runThread();
    return true;
}

void ImageManager::addImage(QString image_path)
{
    images.append(new Image(image_path, this));
    qDebug() << "add: " + image_path;
}

QStringList ImageManager::getImageNameList()
{
    QStringList images_name_list;
    for(int i=0;i<images.length();i++)
    {
        images_name_list.append(images[i]->getName());
    }
    return images_name_list;
}

void ImageManager::threadAnalysisComplete()
{
    analysis_thread->quit();

    emit Log("image: " + images[analysis_thread->getCurrentIdx()]->getName());

    images[analysis_thread->getCurrentIdx()]->setAnalysed();
    analysis_stack.pop();
    emit analysisComplete();
    qDebug() << "single analysis completed";

    runThread();
}

ImageManager::~ImageManager()
{
    analysis_thread->quit();
    analysis_thread->wait();
    analysis_thread->deleteLater();
}
