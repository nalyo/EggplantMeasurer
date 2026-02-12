#ifndef UTILS_H
#define UTILS_H
#include <QWidget>
#include <QTextEdit>
#include <QDir>
#include <QTime>

namespace EMUtils {
    enum MaskState {Empty, Body, Leaf, Stalk};

    static double Distance(const QPoint& a, const QPoint& b) { //求两点间距离
         double dis;
         double x, y;
         x = a.x() - b.x();
         y = a.y() - b.y();
         dis = sqrt((x * x + y * y));
         return dis;
     }

    static double Distance(const QLine& l) { //求线段长度
         double dis;
         double x, y;
         QPoint a = l.p1(), b = l.p2();
         x = a.x() - b.x();
         y = a.y() - b.y();
         dis = sqrt((x * x + y * y));
         return dis;
     }

    static void swap(QPoint& a, QPoint& b)
    {
        QPoint temp = a;
        a = b;
        b = temp;
    }

    static QPoint Centralization(const QSize &parent, const QSize &child)
    {
        return QPoint((parent.width() - child.width())/2, (parent.height() - child.height())/2);
    }

    static double imageWidgetAdaptation(const QWidget *widget,const QImage *image)
    {
        double image_wh_rate = image->width() * 1.0 / image->height(), widget_wh_rate = widget->width() * 1.0 / widget->height();
        if(image_wh_rate > widget_wh_rate)
            return widget->width() * 1.0 / image->width();
        else
            return widget->height() * 1.0 / image->height();
    }

    static QStringList getFilesFromDir(QString dir)
    {
        QDir dirinfo(dir);
        if (!dirinfo.exists()) {
            return QStringList();
        }
        dirinfo.setFilter(QDir::Files);
        QStringList filters;
        filters << "*.jpg" << "*.png";
        dirinfo.setNameFilters(filters);
        return dirinfo.entryList(QDir::Files);
    }
}


#endif // UTILS_H
