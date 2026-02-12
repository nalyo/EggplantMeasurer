#ifndef IMAGEMANAGER_H
#define IMAGEMANAGER_H

#include <QVector>
#include <QStack>
#include <QCoreApplication>
#include <Image/image.h>
#include <Thread/analysisthread.h>

class ImageManager : public QObject
{
    Q_OBJECT
public:
    explicit ImageManager(QObject *parent = nullptr);
    ~ImageManager();
    void addImage(QString image_path);
    QStringList getImageNameList();
    Image* getImage(int idx){return images[idx];}
    const QVector<Image*>& getImages()const{return images;}
    bool analyseImage(int idx);


private:
    void runThread();
    QVector<Image*> images;
    AnalysisThread *analysis_thread;//分析线程
    QStack<int> analysis_stack;//分析栈
    torch::jit::script::Module module;//模型
private slots:
    void threadAnalysisComplete();
signals:
    void analysisComplete();
    void Log(QString);
};

#endif // IMAGEMANAGER_H
