#ifndef INFOWIDGET_H
#define INFOWIDGET_H

#include <QWidget>
#include <QMouseEvent>

#include <Widget/infolabel.h>
#include <Image/image.h>

class InfoWidget : public QWidget
{
    Q_OBJECT
public:
    explicit InfoWidget(QWidget *parent = nullptr);
    void setImage(Image* image, bool* mask_state, OpencvUtils::ImageDisplayType type);
    void setScale(){if(image)is_set_scale = true;}

private:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

    InfoLabel* label_dst = nullptr;
    Image* image = nullptr;
    bool is_pressed = false, is_set_scale = false;
    QPoint point_start, point_end;
signals:
    void setScaleComplete();
};

#endif // INFOWIDGET_H
