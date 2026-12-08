#include "convolutionutil.h"
#include "cmath"

[[nodiscard]] ConvolutionUtil::RgbTuple ConvolutionUtil::convolution(
    std::vector<QRgb *> data, NormalizedMask mask, size_t N, size_t M, TransformPixels transform)
{
    return transform(data, N, M, mask);
}

[[nodiscard]] uchar ConvolutionUtil::convolutionGrayscale(std::vector<uchar *> data,
                                                          NormalizedMask mask,
                                                          size_t N,
                                                          size_t M,
                                                          TransformPixelsGrayscale transform)
{
    return transform(data, N, M, mask);
}

[[nodiscard]] ConvolutionUtil::RgbTuple ConvolutionUtil::convolutionByValue(
    std::vector<std::vector<QRgb>> data, NormalizedMask mask, TransformPixels transform)
{
    const size_t M = data.size();
    const size_t N = data[0].size();

    std::vector<QRgb *> data_adapter(M, nullptr);
    for (int i = 0; i < M; ++i)
        data_adapter[i] = data[i].data();

    return transform(data_adapter, M, N, mask);
}

[[nodiscard]] uchar ConvolutionUtil::convolutionGrayscaleByValue(
    std::vector<std::vector<uchar>> data, NormalizedMask mask, TransformPixelsGrayscale transform)
{
    const size_t M = data.size();
    const size_t N = data[0].size();

    std::vector<uchar *> data_adapter(M, nullptr);
    for (int i = 0; i < M; ++i)
        data_adapter[i] = data[i].data();

    return transform(data_adapter, M, N, mask);
}

std::vector<std::vector<float>> ConvolutionUtil::generateGaussianMask(float k, size_t n)
{
    std::vector<std::vector<float>> mask(
        n, std::vector<float>(n, 0.0f)
    );

    float sigma = k / 2.355f;

    float center = (n - 1) / 2.0f;
    float sum = 0.0f;

    for (size_t i = 0; i < n; ++i) {
        for (size_t j = 0; j < n; ++j) {

            float x = i - center;
            float y = j - center;

            float value = std::exp(
                -(x * x + y * y) / (2.0f * sigma * sigma)
            );

            mask[j][i] = value;
            sum += value;
        }
    }

    for (size_t i = 0; i < n; ++i) {
        for (size_t j = 0; j < n; ++j) {
            mask[j][i] /= sum;
        }
    }

    return mask;
}
