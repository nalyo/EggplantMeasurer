#ifndef OPENCV_H
#define OPENCV_H

#include <opencv2/core/core.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <QImage>
#include <QDebug>

namespace OpencvUtils {
    enum ImageDisplayType {Origin, Binary, Contour};

    struct DetPoint{
        double curvature;
        int index;
    };

    struct LineGeneralFormula{
        double A, B, C;
        LineGeneralFormula(const cv::Point& p1, const cv::Point& p2)
        {
            A = p2.y - p1.y;
            B = p1.x - p2.x;
            C = p2.x*p1.y - p1.x*p2.y;
        }
        LineGeneralFormula(double A, double B, double C)
        {
            this->A = A;
            this->B = B;
            this->C = C;
        }
    };

    static bool CmpCurvature(DetPoint& det_a, DetPoint& det_b){
        return det_a.curvature > det_b.curvature;
    }

    static QPoint cvPoint2QPoint(const cv::Point& p)
    {
        return QPoint(p.x, p.y);
    }

    static cv::Point QPoint2cvPoint(const QPoint& p)
    {
        return cv::Point(p.x(), p.y());
    }

    static double Distance(const cv::Point& a, const cv::Point& b) { //求两点间距离
         double dis;
         double x, y;
         x = a.x - b.x;
         y = a.y - b.y;
         dis = sqrt((x * x + y * y));
         return dis;
     }

    static double calDistanceFromPoint2Line(const cv::Point& p, const LineGeneralFormula& f)
    {
        return abs(f.A*p.x + f.B*p.y + f.C)/sqrt(f.A*f.A+f.B*f.B);
    }

    static cv::Point calInterPoint(const cv::Point& p1, const cv::Point& p2, double pos)
    {
        return p1 + (p2 - p1)*pos;
    }

    static int CalFar(const std::vector<cv::Point>& contour_points, int start, int end, int cur_idx){
        if(start > end) end += contour_points.size();
        int size = contour_points.size(), far_idx = -1;
        double dis = 0;
        cv::Point cur_p = contour_points[cur_idx];
        for(int i=start;i<=end;i++)
        {
            cv::Point p = contour_points[i%size];
            double dis_t = Distance(cur_p, p);
            if(dis_t > dis)
            {
                dis = dis_t;
                far_idx =i%size;
            }
        }
        return far_idx;
    }

    static DetPoint CalCur(const std::vector<cv::Point>& contour_points, int start, int end, float search_range = 0.05){   //最优曲率点计算
        if(start > end) end += contour_points.size();
        QVector<DetPoint> det_points;
        int size = contour_points.size();
        int search_size = size*search_range;
        for(int i=start;i<=end;i++)
        {
            cv::Point p, p1, p2;
            p = contour_points[i%size];
            p1 = contour_points[(i-search_size+size)%size];
            p2 = contour_points[(i+search_size)%size];
            double d1 = Distance(p1, p2), d2 = calDistanceFromPoint2Line(p, LineGeneralFormula(p1, p2));
            det_points.push_back(DetPoint{d2/d1, i%size});
        }
        std::sort(det_points.begin(),det_points.end(), CmpCurvature);
        return det_points[0];
    }

    static DetPoint CalCur(const std::vector<cv::Point>& contour_points, bool* search, float search_range = 0.05){   //最优曲率点计算
        QVector<DetPoint> det_points;
        int size = contour_points.size();
        int search_size = size*search_range;
        for(int i=0;i<size;i++)
        {
            if(!search[i])
            {
                cv::Point p, p1, p2;
                p = contour_points[i%size];
                p1 = contour_points[(i-search_size+size)%size];
                p2 = contour_points[(i+search_size)%size];
                double d1 = Distance(p1, p2), d2 = calDistanceFromPoint2Line(p, LineGeneralFormula(p1, p2));
                det_points.push_back(DetPoint{d2/d1, i%size});
            }
        }
        if(det_points.size() > 1)
        {
            std::sort(det_points.begin(),det_points.end(), CmpCurvature);
        }
        return det_points[0];
    }

    static void padding(bool *list, int start, float search_range, int size)
    {
        int search_start = start - size*search_range, search_end = start + size*search_range;
        for(int i=search_start;i<=search_end;i++)
        {
            list[(i+size)%size] = true;
        }
    }

    static std::vector<int> CalCurs(const std::vector<cv::Point>& contour_points, int start)
    {
        std::vector<int> cur_idx_list;
        int size = contour_points.size();
        float search_range = 0.1;
        bool *search = new bool[size];
        memset(search, false, size * sizeof(bool));
        padding(search, start, search_range, size);
        for(int i=0;i<5;i++)
        {
            DetPoint dp = CalCur(contour_points, search, search_range);
            padding(search, dp.index, search_range, size);
            if(dp.curvature > 0.5)
            {
                cur_idx_list.push_back(dp.index);
            }
        }
        delete []search;
        return cur_idx_list;
    }

    static std::vector<cv::Point> test(const std::vector<cv::Point>& contour_points, int start, int end, float search_range = 0.05){   //最优曲率点计算
        if(start > end) end += contour_points.size();
        QVector<DetPoint> det_points;
        std::vector<cv::Point> test;
        int size = contour_points.size();
        int search_size = size*search_range;
        for(int i=start;i<=end;i++)
        {
            cv::Point p, p1, p2;
            p = contour_points[i%size];
            p1 = contour_points[(i-search_size+size)%size];
            p2 = contour_points[(i+search_size)%size];
            double d1 = Distance(p1, p2), d2 = calDistanceFromPoint2Line(p, LineGeneralFormula(p1, p2));
            det_points.push_back(DetPoint{d2/d1, i%size});
        }
        std::sort(det_points.begin(),det_points.end(), CmpCurvature);
        int chosen_idx =  det_points[0].index;
        test.push_back(contour_points[(chosen_idx-search_size+size)%size]);
        test.push_back(contour_points[(chosen_idx+search_size)%size]);
        test.push_back(contour_points[chosen_idx%size]);
        return test;
    }

    static LineGeneralFormula CalVerticalF(const LineGeneralFormula& f, const cv::Point p)
    {
        return LineGeneralFormula(-f.B, f.A, f.B*p.x-f.A*p.y);
    }

    static int CalVerticalPoint(const std::vector<cv::Point>& contour_points, const LineGeneralFormula& f, int start, int end)
    {
        if(start > end) end += contour_points.size();
        int idx = -1;
        double dis = INT_MAX;
        for(int i=start;i<=end;i++)
        {
            double dis_t = calDistanceFromPoint2Line(contour_points[i%contour_points.size()], f);
            if(dis_t < dis)
            {
                idx = i%contour_points.size();
                dis = dis_t;
            }
        }
        return idx;
    }

    static std::vector<cv::Point> CalConnectPoints(const std::vector<cv::Point>& contour_points, int start_idx, int end_idx, int accuracy=10)
    {
        std::vector<cv::Point> connect_points;
        cv::Point start_point = contour_points[start_idx], end_point = contour_points[end_idx];
        if(start_point.x > end_point.x)
            swap(start_point, end_point);
        LineGeneralFormula f(start_point, end_point);
        for(int i=1;i<accuracy;i++)
        {
            cv::Point inter_point = calInterPoint(start_point, end_point, i*1.0/accuracy);
            LineGeneralFormula f_ver = CalVerticalF(f, inter_point);
            cv::Point vertical_point1 = contour_points[CalVerticalPoint(contour_points, f_ver, start_idx, end_idx)];
            cv::Point vertical_point2 = contour_points[CalVerticalPoint(contour_points, f_ver, end_idx, start_idx)];
            connect_points.push_back((vertical_point1+vertical_point2)/2);
        }
        return connect_points;
    }

    static std::vector<cv::Point> pointSetScale(const std::vector<cv::Point>& contour, float scale_rate)
    {
        std::vector<cv::Point> res(contour.size());
        for(int i=0;i<contour.size();i++)
        {
            res[i] = cv::Point(contour[i]*scale_rate);
        }
        return res;
    }

    static int getNearestPointIdxFromContour(const std::vector<cv::Point>& contour, const cv::Point& target)
    {
        int idx = -1;
        double dis = INT_MAX;
        for(int i=0;i<contour.size();i++)
        {
            int dis_t = Distance(contour[i], target);
            if(dis_t < dis)
            {
                dis = dis_t;
                idx = i;
            }
        }
        return idx;
    }

    static int getNearestPointIdxFromContour(const std::vector<cv::Point>& contour, const QPoint& target)
    {
        return getNearestPointIdxFromContour(contour, QPoint2cvPoint(target));
    }

    static cv::Point getBarycenter(const std::vector<cv::Point>& contour)
    {
        cv::Moments M = cv::moments(contour, true);
        return cv::Point(M.m10/M.m00, M.m01/M.m00);
    }

    static QImage cvMat2QImage(const cv::Mat &mat)
    {
        QImage image;
        switch(mat.type())
        {
        case CV_8UC1:
            // QImage构造：数据，宽度，高度，每行多少字节，存储结构
            image = QImage((const unsigned char*)mat.data, mat.cols, mat.rows, mat.step, QImage::Format_Grayscale8);
            break;
        case CV_8UC3:
            image = QImage((const unsigned char*)mat.data, mat.cols, mat.rows, mat.step, QImage::Format_RGB888);
//            image = image.rgbSwapped(); // BRG转为RGB
            // Qt5.14增加了Format_BGR888
            // image = QImage((const unsigned char*)mat.data, mat.cols, mat.rows, mat.cols * 3, QImage::Format_BGR888);
            break;
        case CV_8UC4:
            image = QImage((const unsigned char*)mat.data, mat.cols, mat.rows, mat.step, QImage::Format_ARGB32);
            break;
        case CV_16UC4:
            image = QImage((const unsigned char*)mat.data, mat.cols, mat.rows, mat.step, QImage::Format_RGBA64);
            image = image.rgbSwapped(); // BRG转为RGB
            break;
        }
        return image;
    }

}

#endif // OPENCV_H
