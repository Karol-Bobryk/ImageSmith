#ifndef IMAGEEFFECTPROCESSOR_H
#define IMAGEEFFECTPROCESSOR_H

#include <QImage>
#include <QRgbaFloat>
#include "convolutionutil.h"

namespace ImageEffectProcessor {

QImage applyAdditionEffect(QImage oldImage, QRgb value);
QImage applySubstractionEffect(QImage oldImage, QRgb value);
QImage applyMultiplicationEffect(QImage oldImage, QRgbaFloat<float> value);
QImage applyDivideEffect(QImage oldImage, QRgbaFloat<float> value);
QImage applyChangeBrightness(QImage oldImage, float ratio);
QImage applyGrayscaleConversionColorometric(QImage oldImage);
QImage applyGrayscaleConversionLinear(QImage oldImage);
// filters
std::tuple<float, float, float> transformSmoothingFilter(std::vector<QRgb *> &data,
                                                         size_t N,
                                                         size_t M,
                                                         std::vector<std::vector<float>> mask);

std::tuple<float, float, float> transformMedianFilter(std::vector<QRgb *> &data,
                                                      size_t N,
                                                      size_t M,
                                                      std::vector<std::vector<float>> mask);

uchar transformHighPass(std::vector<uchar *> &data,
                        size_t N,
                        size_t M,
                        std::vector<std::vector<float>> mask);

uchar transformEdgeFilter(std::vector<uchar *> &data,
                          size_t N,
                          size_t M,
                          std::vector<std::vector<float>> mask);

QImage applyConvolution(QImage oldImage,
                        std::vector<std::vector<float>> mask,
                        TransformFunction fnc);

QImage applyConvolutionGrayscale(QImage oldImage,
                                 std::vector<std::vector<float>> mask,
                                 TransformFunctionGrayscale fnc);

void convoluteScanline(
    std::vector<QRgb *> scanlines,
    std::vector<std::vector<float>> mask,
    QRgb *out,
    size_t len,
    TransformFunction fnc,
    size_t x_offset = 0 // this is the offset taken from both the left and right of the scanline
);

void convoluteScanlineGrayscale(std::vector<uchar *> scanlines,
                                std::vector<std::vector<float>> mask,
                                uchar *out,
                                size_t len,
                                TransformFunctionGrayscale fnc,
                                size_t x_offset);

std::vector<QRgb *> getScanlineRange(
    QImage image,
    int range_start,
    int range_end,
    QRgb *fake_scanline = nullptr // used for out of bounds scanline requests,
                                  // has to be allocated by the user
);

std::vector<uchar *> getScanlineRangeGrayscale(QImage image,
                                               int range_start,
                                               int range_end,
                                               uchar *fake_scanline = nullptr);

// if data is taken out of range this function will compensate  by default value
std::vector<std::vector<QRgb>> createRgbMatrixFromImage(QImage image,
                                                        int center_x,
                                                        int center_y,
                                                        size_t width,
                                                        size_t height,
                                                        QRgb default_value = 0x00000000);

std::vector<std::vector<uchar>> createGrayscaleMatrixFromImage(QImage image,
                                                               int center_x,
                                                               int center_y,
                                                               size_t width,
                                                               size_t height,
                                                               uchar default_value = 0x0);
}; // namespace ImageEffectProcessor

#endif // IMAGEEFFECTPROCESSOR_H
