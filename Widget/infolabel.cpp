#include "infolabel.h"

InfoLabel::InfoLabel(QWidget *parent) : QLabel(parent)
{
    cur_image = QImage();
    this->pen_red = QPen(Qt::red, 20, Qt::SolidLine, Qt::RoundCap);
    this->pen_green = QPen(Qt::green, 40, Qt::SolidLine, Qt::RoundCap);
}

void InfoLabel::setImage(Image* image, bool* mask_state, OpencvUtils::ImageDisplayType type)
{
    this->cur_image = OpencvUtils::cvMat2QImage(image->getDstImage(type, mask_state));
    const QWidget* parent = (QWidget*)this->parent();
    this->scale_ratio = EMUtils::imageWidgetAdaptation((QWidget*)this->parent(), &cur_image);
    this->resize(cur_image.width() * scale_ratio, cur_image.height() * scale_ratio);
    this->move(EMUtils::Centralization(parent->size(), this->size()));

    this->lines = image->getLines(mask_state);
    this->line_scale = image->getScaleLine();
}

void InfoLabel::drawEline(QPainter &painter, const ELine &line)
{
    QPoint endpoint1 = line.ed1(), endpoint2 = line.ed2();
    if(endpoint1.rx() > endpoint2.rx())
    {
        EMUtils::swap(endpoint1, endpoint2);
    }
    QVector<QPoint> connect_points = line.getConnectPoints();
    int size = connect_points.size();
    if(size == 0)
    {
        painter.setPen(pen_red);
        painter.drawLine(endpoint1 * scale_ratio, endpoint2 * scale_ratio);
        painter.setPen(pen_green);
        painter.drawPoint(endpoint1 * scale_ratio);
        painter.drawPoint(endpoint2 * scale_ratio);
    }else{
        painter.setPen(pen_red);
        painter.drawLine(endpoint1 * scale_ratio, connect_points[0] * scale_ratio);
        painter.setPen(pen_green);
        painter.drawPoint(endpoint1 * scale_ratio);
        for(int i=0;i<size-1;i++)
        {
            painter.setPen(pen_red);
            painter.drawLine(connect_points[i] * scale_ratio, connect_points[i+1] * scale_ratio);
            painter.setPen(pen_green);
            painter.drawPoint(connect_points[i] * scale_ratio);
        }
        painter.setPen(pen_red);
        painter.drawLine(connect_points[size-1] * scale_ratio, endpoint2 * scale_ratio);
        painter.setPen(pen_green);
        painter.drawPoint(connect_points[size-1] * scale_ratio);
        painter.drawPoint(endpoint2 * scale_ratio);
    }
}

void InfoLabel::paintEvent(QPaintEvent *)
{
    if(cur_image.isNull())
        return;
    this->pen_red.setWidth(20 * scale_ratio);
    this->pen_green.setWidth(40 * scale_ratio);
    this->font_green.setPointSize(60 * scale_ratio);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing,true);
    painter.setPen(pen_red);
    painter.drawPixmap(0, 0, width(), height(), QPixmap::fromImage(cur_image));
    for(int i=0;i<lines.size();i++)
    {
        drawEline(painter, lines[i]);
    }
    painter.setPen(pen_green);
    painter.drawLine(QLine(line_scale.p1() * scale_ratio, line_scale.p2() * scale_ratio));
    painter.setFont(font_green);
    painter.drawText((line_scale.p1() * scale_ratio) - QPoint(0, 40 * scale_ratio), "1cm");
}
