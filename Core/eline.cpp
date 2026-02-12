#include "eline.h"

ELine::ELine(QPoint endpoint1, QPoint endpoint2, QVector<QPoint> connect_points)
{
    this->endpoints[0] = endpoint1;
    this->endpoints[1] = endpoint2;
    if(this->endpoints[0].rx() > this->endpoints[1].rx())
    {
        EMUtils::swap(this->endpoints[0], this->endpoints[1]);
    }
    this->connect_points = connect_points;
}

ELine::ELine(cv::Point endpoint1, cv::Point endpoint2, std::vector<cv::Point> connect_points)
{
    this->endpoints[0] = OpencvUtils::cvPoint2QPoint(endpoint1);
    this->endpoints[1] = OpencvUtils::cvPoint2QPoint(endpoint2);
    if(this->endpoints[0].rx() > this->endpoints[1].rx())
    {
        EMUtils::swap(this->endpoints[0], this->endpoints[1]);
    }
    for(int i=0;i<connect_points.size();i++)
    {
        this->connect_points.append(OpencvUtils::cvPoint2QPoint(connect_points[i]));
    }
}

double ELine::getLength() const
{
    if(connect_points.size() == 0)
    {
        return EMUtils::Distance(endpoints[0], endpoints[1]);
    }
    double length = 0;
    length += EMUtils::Distance(endpoints[0], connect_points[0]);
    for(int i=0;i<connect_points.size()-1;i++)
    {
        length += EMUtils::Distance(connect_points[i], connect_points[i+1]);
    }
    length += EMUtils::Distance(connect_points[connect_points.size()-1], endpoints[1]);
    return length;
}
