#include "imageeffectprocessor.h"
#include "userinpututil.h"

#include <QRgbaFloat16>
#include <QtCore/qdebug.h>

QImage ImageEffectProcessor::applyAdditionEffect(QImage oldImage, QRgb value)
{
    QImage newImage = oldImage.copy();

    for (int y = 0; y < newImage.height(); ++y) {
        QRgb *line = reinterpret_cast<QRgb *>(newImage.scanLine(y));
        for (int x = 0; x < newImage.width(); ++x) {
            QRgb &rgb = line[x];
            line[x] = qRgba(std::min(qRed(rgb) + qRed(value), 255),
                            std::min(qGreen(rgb) + qGreen(value), 255),
                            std::min(qBlue(rgb) + qBlue(value), 255),
                            std::min(qAlpha(rgb) + qAlpha(value), 255));
        }
    }

    return newImage;
}

QImage ImageEffectProcessor::applySubstractionEffect(QImage oldImage, QRgb value)
{
    QImage newImage = oldImage.copy();

    for (int y = 0; y < newImage.height(); ++y) {
        QRgb *line = reinterpret_cast<QRgb *>(newImage.scanLine(y));
        for (int x = 0; x < newImage.width(); ++x) {
            QRgb &rgb = line[x];
            line[x] = qRgba(std::max(qRed(rgb) - qRed(value), 0),
                            std::max(qGreen(rgb) - qGreen(value), 0),
                            std::max(qBlue(rgb) - qBlue(value), 0),
                            std::max(qAlpha(rgb) - qAlpha(value), 0));
        }
    }

    return newImage;
}

QImage ImageEffectProcessor::applyMultiplicationEffect(QImage oldImage, QRgbaFloat<float> value)
{
    QImage newImage = oldImage.copy();

    for (int y = 0; y < newImage.height(); ++y) {
        QRgb *line = reinterpret_cast<QRgb *>(newImage.scanLine(y));
        for (int x = 0; x < newImage.width(); ++x) {
            QRgb &rgb = line[x];
            line[x] = qRgba((int) UserInputUtil::clamp(qRed(rgb) * value.red(),
                                                       InputType::RGBA_UNIT),
                            (int) UserInputUtil::clamp(qGreen(rgb) * value.green(),
                                                       InputType::RGBA_UNIT),
                            (int) UserInputUtil::clamp(qBlue(rgb) * value.blue(),
                                                       InputType::RGBA_UNIT),
                            (int) UserInputUtil::clamp(qAlpha(rgb) * value.alpha(),
                                                       InputType::RGBA_UNIT));
        }
    }

    return newImage;
}

QImage ImageEffectProcessor::applyDivideEffect(QImage oldImage, QRgbaFloat<float> value)
{
    QImage newImage = oldImage.copy();

    float red = value.red();
    float green = value.green();
    float blue = value.blue();
    float alpha = value.alpha();

    if (red == 0 || green == 0 || blue == 0 || alpha == 0) {
        throw std::runtime_error("cannot divide by zero");
    }

    for (int y = 0; y < newImage.height(); ++y) {
        QRgb *line = reinterpret_cast<QRgb *>(newImage.scanLine(y));
        for (int x = 0; x < newImage.width(); ++x) {
            QRgb &rgb = line[x];
            line[x] = qRgba((int) UserInputUtil::clamp((float) qRed(rgb) / red,
                                                       InputType::RGBA_UNIT),
                            (int) UserInputUtil::clamp((float) qGreen(rgb) / green,
                                                       InputType::RGBA_UNIT),
                            (int) UserInputUtil::clamp((float) qBlue(rgb) / blue,
                                                       InputType::RGBA_UNIT),
                            (int) UserInputUtil::clamp((float) qAlpha(rgb) / alpha,
                                                       InputType::RGBA_UNIT));
        }
    }

    return newImage;
}

QImage ImageEffectProcessor::applyChangeBrightness(QImage oldImage, float ratio)
{
    QImage newImage = oldImage.copy();

    for (int y = 0; y < newImage.height(); ++y) {
        QRgb *line = reinterpret_cast<QRgb *>(newImage.scanLine(y));
        for (int x = 0; x < newImage.width(); ++x) {
            QRgb &rgb = line[x];
            line[x] = qRgba((int) std::min(255.0f, (float) qRed(rgb) * ratio),
                            (int) std::min(255.0f, (float) qGreen(rgb) * ratio),
                            (int) std::min(255.0f, (float) qBlue(rgb) * ratio),
                            qAlpha(rgb));
        }
    }

    return newImage;
}

QImage ImageEffectProcessor::applyGrayscaleConversionColorometric(QImage oldImage)
{
    QImage newImageGrayscale(oldImage.width(), oldImage.height(), QImage::Format::Format_Grayscale8);

    for (int y = 0; y < oldImage.height(); ++y) {
        const QRgb *line = reinterpret_cast<const QRgb *>(oldImage.scanLine(y));
        quint8 *new_line = reinterpret_cast<quint8 *>(newImageGrayscale.scanLine(y));

        for (int x = 0; x < oldImage.width(); ++x) {
            QRgb const &rgb = line[x];
            quint8 &gray = new_line[x];

            gray = (quint8) std::min(255,
                                     (int) (0.2126f * (float) qRed(rgb)
                                            + 0.7152f * (float) qGreen(rgb)
                                            + 0.0722f * (float) qBlue(rgb)));
        }
    }

    return newImageGrayscale;
}

QImage ImageEffectProcessor::applyGrayscaleConversionLinear(QImage oldImage)
{
    QImage newImageGrayscale(oldImage.width(), oldImage.height(), QImage::Format::Format_Grayscale8);

    for (int y = 0; y < oldImage.height(); ++y) {
        const QRgb *line = reinterpret_cast<const QRgb *>(oldImage.scanLine(y));
        quint8 *new_line = reinterpret_cast<quint8 *>(newImageGrayscale.scanLine(y));

        for (int x = 0; x < oldImage.width(); ++x) {
            QRgb const &rgb = line[x];
            quint8 &gray = new_line[x];

            gray = (quint8) std::min(255,
                                     (int) ((0.33f) * (float) qRed(rgb)
                                            + (0.33f) * (float) qGreen(rgb)
                                            + (0.33f) * (float) qBlue(rgb)));
        }
    }

    return newImageGrayscale;
}

std::tuple<float, float, float> ImageEffectProcessor::transformSmoothingFilter(
    std::vector<QRgb *> &data, size_t N, size_t M, std::vector<std::vector<float>> mask)
{
    float red_sum = 0.0f;
    float green_sum = 0.0f;
    float blue_sum = 0.0f;

    for (int y = 0; y < M; ++y) {
        for (int x = 0; x < N; ++x) {
            red_sum += qRed(data[y][x]) * mask[y][x];
            green_sum += qGreen(data[y][x]) * mask[y][x];
            blue_sum += qBlue(data[y][x]) * mask[y][x];
        }
    }

    return std::make_tuple(red_sum, green_sum, blue_sum);
}

std::tuple<float, float, float> ImageEffectProcessor::transformMedianFilter(
    std::vector<QRgb *> &data, size_t N, size_t M, std::vector<std::vector<float>> mask)
{
    std::vector<int> red_values;
    std::vector<int> green_values;
    std::vector<int> blue_values;

    for (int y = 0; y < M; ++y) {
        for (int x = 0; x < N; ++x) {
            red_values.push_back(qRed(data[y][x]) * mask[y][x]);
            green_values.push_back(qGreen(data[y][x]) * mask[y][x]);
            blue_values.push_back(qBlue(data[y][x]) * mask[y][x]);
        }
    }

    std::sort(red_values.begin(), red_values.end());
    std::sort(green_values.begin(), green_values.end());
    std::sort(blue_values.begin(), blue_values.end());

    return std::make_tuple(red_values[red_values.size() / 2],
                           green_values[green_values.size() / 2],
                           blue_values[blue_values.size() / 2]);
}

uchar ImageEffectProcessor::transformEdgeFilter(std::vector<uchar *> &data,
                                                size_t N,
                                                size_t M,
                                                std::vector<std::vector<float>> /* unused */)
{
    std::vector<std::vector<float>> sobel_x = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};

    std::vector<std::vector<float>> sobel_y = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};

    int gx = 0, gy = 0;
    int sum_x = 0, sum_y = 0;

    for (int y = 0; y < M; ++y) {
        for (int x = 0; x < N; ++x) {
            sum_x += sobel_x[y][x];
            sum_y += sobel_y[y][x];

            gx += sobel_x[y][x] * data[y][x];
            gy += sobel_y[y][x] * data[y][x];
        }
    }

    double magnitude = std::sqrt(gx * gx + gy * gy);

    return std::min((int) magnitude, 255);
}

uchar ImageEffectProcessor::transformHighPass(std::vector<uchar *> &data,
                                              size_t N,
                                              size_t M,
                                              std::vector<std::vector<float>> mask)
{
    float value_sum = 0.0f;

    for (int y = 0; y < M; ++y) {
        for (int x = 0; x < N; ++x) {
            value_sum += data[y][x] * mask[y][x];
        }
    }

    value_sum = std::min(value_sum, 255.0f);

    return (int) value_sum;
}

void ImageEffectProcessor::convoluteScanline(std::vector<QRgb *> scanlines,
                                             std::vector<std::vector<float>> mask,
                                             QRgb *out,
                                             size_t len,
                                             TransformFunction fnc,
                                             size_t x_offset)
{
    assert(x_offset < len);

    const size_t mask_height = mask.size();
    const size_t mask_width = mask[0].size();

    std::vector<QRgb *> matrix_start(mask_height);

    for (int x = x_offset; x < len - x_offset; ++x) {
        for (int h = 0; h < mask_height; ++h)
            matrix_start[h] = scanlines[h] + x - x_offset;

        QRgb &rgb = out[x];
        auto [red_conv, green_conv, blue_conv] = ConvolutionUtil::convolution(matrix_start,
                                                                              mask,
                                                                              mask_height,
                                                                              mask_width,
                                                                              fnc);

        rgb = qRgb((int) red_conv, (int) green_conv, (int) blue_conv);
    }
}

void ImageEffectProcessor::convoluteScanlineGrayscale(std::vector<uchar *> scanlines,
                                                      std::vector<std::vector<float>> mask,
                                                      uchar *out,
                                                      size_t len,
                                                      TransformFunctionGrayscale fnc,
                                                      size_t x_offset)
{
    assert(x_offset < len);

    const size_t mask_height = mask.size();
    const size_t mask_width = mask[0].size();

    std::vector<uchar *> matrix_start(mask_height);

    for (int x = x_offset; x < len - x_offset; ++x) {
        for (int h = 0; h < mask_height; ++h)
            matrix_start[h] = scanlines[h] + x - x_offset;

        out[x] = ConvolutionUtil::convolutionGrayscale(matrix_start,
                                                       mask,
                                                       mask_height,
                                                       mask_width,
                                                       fnc);
    }
}

std::vector<QRgb *> ImageEffectProcessor::getScanlineRange(QImage image,
                                                           int range_start,
                                                           int range_end,
                                                           QRgb *fake_scanline)
{
    assert(range_end > range_start);

    size_t ret_size = range_end - range_start + 1;
    std::vector<QRgb *> ret(ret_size, nullptr);

    for (size_t i = 0; i < ret_size; ++i) {
        int y_pos = range_start + i;

        if (y_pos < 0 || y_pos >= image.height())
            ret[i] = fake_scanline;
        else
            ret[i] = reinterpret_cast<QRgb *>(image.scanLine(y_pos));
    }

    return ret;
}

std::vector<uchar *> ImageEffectProcessor::getScanlineRangeGrayscale(QImage image,
                                                                     int range_start,
                                                                     int range_end,
                                                                     uchar *fake_scanline)
{
    assert(range_end > range_start);

    size_t ret_size = range_end - range_start + 1;
    std::vector<uchar *> ret(ret_size, nullptr);

    for (size_t i = 0; i < ret_size; ++i) {
        int y_pos = range_start + i;

        if (y_pos < 0 || y_pos >= image.height())
            ret[i] = fake_scanline;
        else
            ret[i] = image.scanLine(y_pos);
    }

    return ret;
}

std::vector<std::vector<QRgb>> ImageEffectProcessor::createRgbMatrixFromImage(
    QImage image, int center_x, int center_y, size_t width, size_t height, QRgb default_value)
{
    using Matrix = std::vector<std::vector<QRgb>>;

    int x_offset = width / 2;
    int y_offset = height / 2;

    Matrix matrix(height, std::vector<QRgb>(width, default_value));

    for (int y = center_y - y_offset, m_y = 0; y <= center_y + y_offset; ++y, ++m_y)
        for (int x = center_x - x_offset, m_x = 0; x <= center_x + x_offset; ++x, ++m_x)
            if (y < 0 || x < 0 || y >= image.height() || x >= image.width())
                continue;
            else
                matrix[m_y][m_x] = reinterpret_cast<const QRgb *>(image.constScanLine(y))[x];

    return matrix;
}

std::vector<std::vector<uchar>> ImageEffectProcessor::createGrayscaleMatrixFromImage(
    QImage image, int center_x, int center_y, size_t width, size_t height, uchar default_value)
{
    using Matrix = std::vector<std::vector<uchar>>;

    int x_offset = width / 2;
    int y_offset = height / 2;

    Matrix matrix(height, std::vector<uchar>(width, default_value));

    for (int y = center_y - y_offset, m_y = 0; y <= center_y + y_offset; ++y, ++m_y)
        for (int x = center_x - x_offset, m_x = 0; x <= center_x + x_offset; ++x, ++m_x)
            if (y < 0 || x < 0 || y >= image.height() || x >= image.width())
                continue;
            else
                matrix[m_y][m_x] = image.constScanLine(y)[x];

    return matrix;
}

QImage ImageEffectProcessor::applyConvolution(QImage oldImage,
                                              std::vector<std::vector<float>> mask,
                                              TransformFunction fnc)
{
    QImage newImage(oldImage.width(), oldImage.height(), QImage::Format::Format_RGB32);

    const size_t mask_height = mask.size();
    const size_t mask_width = mask[0].size();

    const int height_offset = mask.size() / 2;
    const int width_offset = mask[0].size() / 2;

    // middle
    for (int y = height_offset; y < oldImage.height() - height_offset; ++y) {
        std::vector<QRgb *> scanlines = getScanlineRange(oldImage,
                                                         y - height_offset,
                                                         y + height_offset);

        QRgb *new_line = reinterpret_cast<QRgb *>(newImage.scanLine(y));

        convoluteScanline(scanlines, mask, new_line, oldImage.width(), fnc, width_offset);
    }

    const size_t fake_scanline_size = std::max(oldImage.width(), oldImage.height());
    constexpr unsigned int fake_scanline_default_value = 0x00000000;
    std::vector<QRgb> fake_scanline(fake_scanline_size, fake_scanline_default_value);

    // top border no corners
    for (int y = 0; y < height_offset; ++y) {
        std::vector<QRgb *> scanlines = getScanlineRange(oldImage,
                                                         y - height_offset,
                                                         y + height_offset,
                                                         fake_scanline.data());

        QRgb *new_line = reinterpret_cast<QRgb *>(newImage.scanLine(y));

        convoluteScanline(scanlines, mask, new_line, oldImage.width(), fnc, width_offset);
    }

    // bottom border no corners
    for (int y = oldImage.height() - height_offset; y < oldImage.height(); ++y) {
        std::vector<QRgb *> scanlines = getScanlineRange(oldImage,
                                                         y - height_offset,
                                                         y + height_offset,
                                                         fake_scanline.data());

        QRgb *new_line = reinterpret_cast<QRgb *>(newImage.scanLine(y));

        convoluteScanline(scanlines, mask, new_line, oldImage.width(), fnc, width_offset);
    }

    // side border with corners
    for (int y = 0; y < oldImage.height(); ++y) {
        QRgb *new_line = reinterpret_cast<QRgb *>(newImage.scanLine(y));
        // left
        for (int x = 0; x < width_offset; ++x) {
            std::vector<std::vector<QRgb>> matrix = createRgbMatrixFromImage(oldImage,
                                                                             x,
                                                                             y,
                                                                             mask_width,
                                                                             mask_height);

            auto [red_conv, green_conv, blue_conv] = ConvolutionUtil::convolutionByValue(matrix,
                                                                                         mask,
                                                                                         fnc);

            new_line[x] = qRgb((int) red_conv, (int) green_conv, (int) blue_conv);
        }

        // right
        for (int x = oldImage.width() - width_offset; x < oldImage.width(); ++x) {
            std::vector<std::vector<QRgb>> matrix = createRgbMatrixFromImage(oldImage,
                                                                             x,
                                                                             y,
                                                                             mask_width,
                                                                             mask_height);

            auto [red_conv, green_conv, blue_conv] = ConvolutionUtil::convolutionByValue(matrix,
                                                                                         mask,
                                                                                         fnc);

            new_line[x] = qRgb((int) red_conv, (int) green_conv, (int) blue_conv);
        }
    }

    return newImage;
}
QImage ImageEffectProcessor::applyConvolutionGrayscale(QImage oldImage,
                                                       std::vector<std::vector<float>> mask,
                                                       TransformFunctionGrayscale fnc)
{
    QImage newImage(oldImage.width(), oldImage.height(), QImage::Format::Format_Grayscale8);

    const size_t mask_height = mask.size();
    const size_t mask_width = mask[0].size();

    const int height_offset = mask.size() / 2;
    const int width_offset = mask[0].size() / 2;

    // middle
    for (int y = height_offset; y < oldImage.height() - height_offset; ++y) {
        std::vector<uchar *> scanlines = getScanlineRangeGrayscale(oldImage,
                                                                   y - height_offset,
                                                                   y + height_offset);

        uchar *new_line = newImage.scanLine(y);

        convoluteScanlineGrayscale(scanlines, mask, new_line, oldImage.width(), fnc, width_offset);
    }

    const size_t fake_scanline_size = std::max(oldImage.width(), oldImage.height());
    constexpr uchar fake_scanline_default_value = 0x00;
    std::vector<uchar> fake_scanline(fake_scanline_size, fake_scanline_default_value);

    // top border no corners
    for (int y = 0; y < height_offset; ++y) {
        std::vector<uchar *> scanlines = getScanlineRangeGrayscale(oldImage,
                                                                   y - height_offset,
                                                                   y + height_offset,
                                                                   fake_scanline.data());

        uchar *new_line = newImage.scanLine(y);

        convoluteScanlineGrayscale(scanlines, mask, new_line, oldImage.width(), fnc, width_offset);
    }

    // bottom border no corners
    for (int y = oldImage.height() - height_offset; y < oldImage.height(); ++y) {
        std::vector<uchar *> scanlines = getScanlineRangeGrayscale(oldImage,
                                                                   y - height_offset,
                                                                   y + height_offset,
                                                                   fake_scanline.data());

        uchar *new_line = newImage.scanLine(y);

        convoluteScanlineGrayscale(scanlines, mask, new_line, oldImage.width(), fnc, width_offset);
    }

    // side border with corners
    for (int y = 0; y < oldImage.height(); ++y) {
        uchar *new_line = newImage.scanLine(y);
        // left
        for (int x = 0; x < width_offset; ++x) {
            std::vector<std::vector<uchar>> matrix = createGrayscaleMatrixFromImage(oldImage,
                                                                                    x,
                                                                                    y,
                                                                                    mask_width,
                                                                                    mask_height);

            new_line[x] = ConvolutionUtil::convolutionGrayscaleByValue(matrix, mask, fnc);
        }

        // right
        for (int x = oldImage.width() - width_offset; x < oldImage.width(); ++x) {
            std::vector<std::vector<uchar>> matrix = createGrayscaleMatrixFromImage(oldImage,
                                                                                    x,
                                                                                    y,
                                                                                    mask_width,
                                                                                    mask_height);

            new_line[x] = ConvolutionUtil::convolutionGrayscaleByValue(matrix, mask, fnc);
        }
    }

    return newImage;
}