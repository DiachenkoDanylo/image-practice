#include <iostream>
#include <opencv2/opencv.hpp>

#include "image_processor.hpp"

int main()
{
    cv::Mat image = cv::imread("image.png");

    if (image.empty())
    {
        std::cerr << "Failed to open image.png\n";
        return 1;
    }

    cv::Mat rotated = rotate180(image);

    if (!cv::imwrite("output.jpg", rotated))
    {
        std::cerr << "Failed to save output.jpg\n";
        return 1;
    }

    std::cout << "Image rotated and saved to output.jpg\n";

    return 0;
}
