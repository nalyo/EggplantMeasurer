#ifndef MODEL_H
#define MODEL_H

#include <Utils/opencv.h>
#undef slots
#include <torch/script.h>
#include <torch/cuda.h>
#define slots Q_SLOTS


namespace ModelUtils {
    enum Classes {Background, EggplantBody, EggplantLeaf, EggplantStalk};
    static const int width = 448, height = 448;

    static torch::Tensor matToTensor(const cv::Mat &mat)
    {
        torch::TensorOptions option(torch::kByte);
        torch::Tensor tensor = torch::from_blob(mat.data, {1, mat.rows, mat.cols, mat.channels()}, option).permute({0, 3, 1, 2});
        tensor = tensor.toType(torch::kFloat);
        // Normalization
        tensor = tensor.div(255);
        tensor[0][0] = tensor[0][0].sub_(0.485).div_(0.229);
        tensor[0][1] = tensor[0][1].sub_(0.456).div_(0.224);
        tensor[0][2] = tensor[0][2].sub_(0.406).div_(0.225);
        return tensor;
    }

    static torch::Tensor forward(torch::jit::script::Module &module, const cv::Mat &mat)
    {
        cv::Mat scale_mat(width, height, CV_8UC3);
        cv::resize(mat, scale_mat, cv::Size(width, height), 0, 0, cv::INTER_CUBIC);
        torch::Tensor input = matToTensor(scale_mat);
        std::vector<torch::jit::IValue> inputs;
        inputs.push_back(input);
        torch::Tensor output = module.forward(inputs).toTensor();
        scale_mat.release();
        return output.squeeze();
    }
}

#endif // MODEL_H
