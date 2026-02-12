#ifndef INFOLABEL_H
#define INFOLABEL_H

#include <QLabel>
#include <QPainter>
#include <Utils/opencv.h>
#include <Image/image.h>

class InfoLabel : public QLabel
{
    Q_OBJECT
public:
    explicit InfoLabel(QWidget *parent = nullptr);
    void setImage(Image*, bool* mask_state, OpencvUtils::ImageDisplayType);
    void setLineScale(const QLine ls){this->line_scale = ls;}
    double getImgaeScaleRatio(){return scale_ratio;}

private:
    void drawEline(QPainter&, const ELine&);
    void paintEvent(QPaintEvent *) override;
    QImage cur_image;
    QVector<ELine> lines;
    QLine line_scale;
    QVector<QPoint> test;
    double scale_ratio = 1;
    QPen pen_red, pen_green;
    QFont font_green;
signals:

};

#endif // INFOLABEL_H
