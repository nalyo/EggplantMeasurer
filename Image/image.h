#ifndef IMAGE_H
#define IMAGE_H

#include <QObject>
#include <Utils/opencv.h>
#include <QFileInfo>
#include <Utils/utils.h>
#include <Utils/model.h>
#include <Core/eline.h>

class Image : public QObject
{
    Q_OBJECT
public:
    explicit Image(QString, QObject *parent);
    ~Image();

    QString getPath(){return image_path;}
    QString getName(){return image_name;}
    const cv::Mat& getSrcImage()const{return src;}
    const cv::Mat& getDstImage(OpencvUtils::ImageDisplayType type, bool *mask_state);
    void setDstImage(cv::Mat &mat);
    bool isAnalysing()const{return is_analysing;}
    void setAnalysing(){is_analysing = true;}
    bool isAnalysed()const{return is_analysed;}
    void setAnalysed(){is_analysed = true;}
    double getBodyLength();
    double getStalkLength();
    QVector<double> getLeaveLength();
    int getWidth()const{return width;}
    int getHeight()const{return height;}
    QVector<ELine> getLines(bool *mask_state);
    const QLine& getScaleLine(){return line_scale;}
    void setScaleLine(QLine ls){line_scale = ls;}
    void lengthInfoAnalysis();
    QVector<QPoint> test;

private:

    QString image_path;
    QString image_name;
    cv::Mat src, dst_binary[4], dst_contour[4], dst_cur;
    std::vector<cv::Point> contours[4];
    QVector<ELine> lines[4];
    QLine line_scale;
    bool is_analysing = false, is_analysed = false;
    int width, height;
    double scale = 1.0;
signals:

};

#endif // IMAGE_H
