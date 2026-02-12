#ifndef ELINE_H
#define ELINE_H

#include <QPoint>
#include <Utils/opencv.h>
#include <Utils/utils.h>

class ELine
{
public:
    ELine(QPoint, QPoint, QVector<QPoint> cps= QVector<QPoint>());
    ELine(cv::Point, cv::Point, std::vector<cv::Point> cps= std::vector<cv::Point>());
    const QPoint& ed1()const{return endpoints[0];}
    const QPoint& ed2()const{return endpoints[1];}
    const QVector<QPoint>& getConnectPoints()const{return connect_points;}
    double getLength()const;
private:
    QPoint endpoints[2];
    QVector<QPoint> connect_points;
};

#endif // ELINE_H
