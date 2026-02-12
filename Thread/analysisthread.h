#ifndef ANALYSISTHREAD_H
#define ANALYSISTHREAD_H

#include <QThread>
#include <Utils/model.h>
#include <Image/image.h>

class AnalysisThread : public QThread
{
    Q_OBJECT
public:
    explicit AnalysisThread(torch::jit::script::Module*, QVector<Image*>*, QObject *parent = nullptr);
    void setAnalysisIdx(int idx){current_idx = idx;}
    int getCurrentIdx()const{return current_idx;}

protected:
    void run() override;
private:
    QVector<Image*>* images;
    torch::jit::script::Module* module;//模型
    int current_idx = -1;
private slots:
signals:
    void analysisComplete();
};

#endif // ANALYSISTHREAD_H
