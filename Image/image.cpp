#include "image.h"

Image::Image(QString image_path, QObject *parent) : QObject(parent)
{
    this->image_path = image_path;
    this->image_name = QFileInfo(image_path).fileName();
    this->src = cv::imread(image_path.toLocal8Bit().data());
    cv::cvtColor(src, src, cv::COLOR_BGR2RGB);
    this->width = src.cols;
    this->height = src.rows;
    QPoint line_start = QPoint(int(width*1.0/6), int(height*5.0/6)), line_end = line_start + QPoint(int(width*1.0/12), 0);
    this->line_scale = QLine(line_start, line_end);
}

void Image::setDstImage(cv::Mat &mat)
{
    cv::Mat scale_mat(src.cols, src.rows, CV_8UC4);
    cv::resize(mat, scale_mat, cv::Size(src.cols, src.rows), 0, 0, cv::INTER_CUBIC);
    cv::split(scale_mat, dst_binary);
    dst_binary[ModelUtils::Background].setTo(255);
    dst_contour[ModelUtils::Background] = cv::Mat::zeros(dst_binary[ModelUtils::Background].size(),CV_8UC1);
    dst_contour[ModelUtils::Background].setTo(255);
    dst_binary[ModelUtils::EggplantBody] = dst_binary[ModelUtils::EggplantBody] | dst_binary[ModelUtils::EggplantLeaf];

    float wh_rate = src.cols * 1.0 / src.rows;
    for(int i=1;i<4;i++)
    {
        cv::Mat scale_binary(cv::Size(200, 200 / wh_rate), CV_8UC3);
        cv::resize(dst_binary[i], scale_binary, scale_binary.size(), 0, 0, cv::INTER_CUBIC);


        cv::Mat element = getStructuringElement(cv::MORPH_RECT, cv::Size(3, 3));
        cv::morphologyEx(scale_binary, scale_binary, cv::MORPH_DILATE, element);

        std::vector<cv::Vec4i> hierarchy;
        std::vector<std::vector<cv::Point>> contour;
        findContours(scale_binary, contour, hierarchy, cv::RETR_TREE, cv::CHAIN_APPROX_NONE, cv::Point());
        contours[i] = OpencvUtils::pointSetScale(contour[0], src.cols / 200);
        cv::Mat scale_contour = cv::Mat::zeros(scale_binary.size(), CV_8UC1);
        cv::drawContours(scale_contour, contour, 0, cv::Scalar(255), 1, 8, hierarchy);
        dst_contour[i] = cv::Mat::zeros(dst_binary[i].size(),CV_8UC1);
        cv::resize(scale_contour, dst_contour[i], dst_contour[i].size(), 0, 0, cv::INTER_CUBIC);
    }
}

void Image::lengthInfoAnalysis()
{
    cv::Mat scale_binary[4];
    float wh_rate = src.cols * 1.0 / src.rows;
    cv::Mat element = getStructuringElement(cv::MORPH_RECT, cv::Size(3, 3));
    for(int i=0;i<4;i++)
    {
        scale_binary[i] = cv::Mat(cv::Size(200, 200 / wh_rate), CV_8UC3);
        cv::resize(dst_binary[i], scale_binary[i], scale_binary[i].size(), 0, 0, cv::INTER_CUBIC);
        cv::morphologyEx(scale_binary[i], scale_binary[i], cv::MORPH_DILATE, element);
    }

    std::vector<std::vector<cv::Point>> c;
    std::vector<cv::Vec4i> hierarchy;
    findContours(scale_binary[ModelUtils::EggplantLeaf]&scale_binary[ModelUtils::EggplantStalk], c, hierarchy, cv::RETR_TREE, cv::CHAIN_APPROX_NONE, cv::Point());
    QPoint central_point = OpencvUtils::cvPoint2QPoint(OpencvUtils::getBarycenter(c[0])) * (src.cols * 1.0 / 200);


    int idx_start = -1, idx_end = -1;
    idx_start = OpencvUtils::getNearestPointIdxFromContour(contours[ModelUtils::EggplantBody], central_point);
    int con_body_length = contours[ModelUtils::EggplantBody].size();
    int cur_idx = OpencvUtils::CalCur(contours[ModelUtils::EggplantBody],
            (idx_start+con_body_length/4)%con_body_length, (idx_start+con_body_length*3/4)%con_body_length).index;
    int far_idx = OpencvUtils::CalFar(contours[ModelUtils::EggplantBody],
            (idx_start+con_body_length/4)%con_body_length, (idx_start+con_body_length*3/4)%con_body_length, idx_start);
    if(abs(cur_idx - far_idx) > 0.1 * con_body_length)
        idx_end = far_idx;
    else
        idx_end = cur_idx;
    lines[ModelUtils::EggplantBody].append(ELine(contours[ModelUtils::EggplantBody][idx_start], contours[ModelUtils::EggplantBody][idx_end],
            OpencvUtils::CalConnectPoints(contours[ModelUtils::EggplantBody], idx_start, idx_end)));


    idx_start = OpencvUtils::getNearestPointIdxFromContour(contours[ModelUtils::EggplantStalk], central_point);
    int con_stalk_length = contours[ModelUtils::EggplantStalk].size();
    idx_end = OpencvUtils::CalCur(contours[ModelUtils::EggplantStalk],
            (idx_start+con_stalk_length/4)%con_stalk_length, (idx_start+con_stalk_length*3/4)%con_stalk_length).index;
    lines[ModelUtils::EggplantStalk].append(ELine(contours[ModelUtils::EggplantStalk][idx_start], contours[ModelUtils::EggplantStalk][idx_end],
            OpencvUtils::CalConnectPoints(contours[ModelUtils::EggplantStalk], idx_start, idx_end)));


    idx_start = OpencvUtils::getNearestPointIdxFromContour(contours[ModelUtils::EggplantLeaf], central_point);
    std::vector<int> cur_idx_list = OpencvUtils::CalCurs(contours[ModelUtils::EggplantLeaf], idx_start);
    for(int i=0;i<cur_idx_list.size();i++)
    {
        lines[ModelUtils::EggplantLeaf].append(ELine(contours[ModelUtils::EggplantLeaf][idx_start],
                                               contours[ModelUtils::EggplantLeaf][cur_idx_list[i]]));
    }
}

const cv::Mat& Image::getDstImage(OpencvUtils::ImageDisplayType type, bool *mask_state)
{
    switch (type) {
        case OpencvUtils::Origin:
            if(!mask_state[EMUtils::MaskState::Empty])
            {
                this->dst_cur = cv::Mat::zeros(src.size(), CV_8UC3);
                cv::Mat mask(src.size(), CV_8UC1);
                for(int i=0;i<4;i++)
                {
                    if(mask_state[i])
                    {
                        mask |= dst_binary[i];
                    }
                    this->src.copyTo(dst_cur, mask);
                }
            }else{
                this->dst_cur = this->src.clone();
            }
            break;
        case OpencvUtils::Binary:
            this->dst_cur = cv::Mat::zeros(src.size(), CV_8UC1);
            for(int i=0;i<4;i++)
            {
                if(mask_state[i])
                {
                    this->dst_cur |= dst_binary[i];
                }
            }
            break;
        case OpencvUtils::Contour:
            this->dst_cur = cv::Mat::zeros(src.size(), CV_8UC1);
            for(int i=0;i<4;i++)
            {
                if(mask_state[i])
                {
                    this->dst_cur |= dst_contour[i];
                }
            }
            break;
    }
    return this->dst_cur;
}

QVector<ELine> Image::getLines(bool *mask_state)
{
    QVector<ELine> display_lines;
    for(int i=1;i<4;i++)
    {
        if(mask_state[ModelUtils::Background] | mask_state[i])
            display_lines.append(lines[i]);
    }
    return display_lines;
}

double Image::getBodyLength()
{
    if(is_analysed)
        return lines[ModelUtils::EggplantBody][0].getLength() * 1.0 / EMUtils::Distance(line_scale) * scale;
    else
        return -1;
}

double Image::getStalkLength()
{
    if(is_analysed)
        return lines[ModelUtils::EggplantStalk][0].getLength() * 1.0 / EMUtils::Distance(line_scale) * scale;
    else
        return -1;
}

QVector<double> Image::getLeaveLength()
{
    QVector<double> length_list;
    if(is_analysed){
        for(int i=0;i<lines[ModelUtils::EggplantLeaf].size();i++)
        {
            length_list.append(lines[ModelUtils::EggplantLeaf][i].getLength() * 1.0 / EMUtils::Distance(line_scale) * scale);
        }
    }else{
        length_list.append(-1);
    }
    return length_list;
}

Image::~Image()
{
    this->src.release();
    for(int i=0;i<4;i++)
    {
        this->dst_binary[i].release();
        this->dst_contour[i].release();
    }
    this->dst_cur.release();
}
