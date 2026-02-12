#include "analysisthread.h"

AnalysisThread::AnalysisThread(torch::jit::script::Module* module, QVector<Image*>* images, QObject *parent) : QThread(parent)
{
    this->module = module;
    this->images = images;
}

void AnalysisThread::run()
{
    torch::Tensor output = ModelUtils::forward(*module, (*images)[current_idx]->getSrcImage());
    output = output.round().mul(255).toType(torch::kU8);
    cv::Mat output_mat(cv::Size(ModelUtils::width, ModelUtils::height), CV_8UC4);
    memcpy((void *)output_mat.data, output.data_ptr(), output.numel() * sizeof(torch::kU8));
    (*images)[current_idx]->setDstImage(output_mat);
    (*images)[current_idx]->lengthInfoAnalysis();
    output_mat.release();
    emit analysisComplete();
}
