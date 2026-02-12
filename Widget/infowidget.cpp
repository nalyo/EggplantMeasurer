#include "infowidget.h"

InfoWidget::InfoWidget(QWidget *parent) : QWidget(parent),
    label_dst(new InfoLabel(this))
{

}

void InfoWidget::setImage(Image *image, bool *mask_state, OpencvUtils::ImageDisplayType type)
{
    this->image = image;
    label_dst->setImage(image, mask_state, type);
    label_dst->update();
}

void InfoWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && is_set_scale) {
        double img_scale_ratio = label_dst->getImgaeScaleRatio();
        point_start = event->pos() - label_dst->pos();
        point_end = point_start;
        label_dst->setLineScale(QLine(point_start / img_scale_ratio, point_end / img_scale_ratio));
        image->setScaleLine(QLine(point_start / img_scale_ratio, point_end / img_scale_ratio));
        is_pressed = true;
        label_dst->update();
    }
}

void InfoWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (is_pressed && is_set_scale) {
        double img_scale_ratio = label_dst->getImgaeScaleRatio();
        point_end = event->pos() - label_dst->pos();
        label_dst->setLineScale(QLine(point_start / img_scale_ratio, point_end / img_scale_ratio));
        image->setScaleLine(QLine(point_start / img_scale_ratio, point_end / img_scale_ratio));
        label_dst->update();
    }
}

void InfoWidget::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && is_pressed && is_set_scale) {
        double img_scale_ratio = label_dst->getImgaeScaleRatio();
        point_end = event->pos() - label_dst->pos();
        label_dst->setLineScale(QLine(point_start / img_scale_ratio, point_end / img_scale_ratio));
        image->setScaleLine(QLine(point_start / img_scale_ratio, point_end / img_scale_ratio));
        label_dst->update();
        is_pressed = false;
        is_set_scale = false;
        emit setScaleComplete();
    }
}
