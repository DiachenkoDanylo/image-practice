#include "image_processor.hpp"

cv::Mat rotate180(const cv::Mat& image)
{
    cv::Mat rotated;
    cv::rotate(image, rotated, cv::ROTATE_180);
    return rotated;
};
