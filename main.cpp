#include <iostream>
#include <string>
#include <cstdlib>
#include <opencv2/opencv.hpp>
#include <Magick++.h>



int main(int argc, char* argv[])
{
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " <image_path> <scaling factor>" << std::endl;
        return 1;
    }

    double scaleFactor;
    if (isdigit(argv[2][0])) {
        std::cout << "Scaling factor set to " << argv[2] << std::endl;
        scaleFactor = atof(argv[2]);
    } else
    {
        std::cout << "Scaling factor not set\n";
        return 1;    }

    std::string imagePath = argv[1];
    // Load and process the image using the specified path
    cv::Mat image = cv::imread(imagePath);
    if (image.empty()) {
        std::cerr << "Error loading image: " << imagePath << std::endl;
        return 1;
    }

    std::cout << "Original Image Size: " << image.cols << " x " << image.rows << std::endl;
    std::cout << "Original size in inches: " << (image.cols / 300.0) << " x " << (image.rows / 300.0) << std::endl;

    // Perform image processing (e.g., upscale)
    cv::Mat _upscaledImage;
    // cv::resize(image, _upscaledImage, cv::Size(), scaleFactor, scaleFactor, cv::INTER_CUBIC);
    cv::resize(image, _upscaledImage, cv::Size(), scaleFactor, scaleFactor, cv::INTER_LANCZOS4);

    // Save the processed image
    std::string outputPath = "upscaled_" + imagePath;
    cv::imwrite(outputPath, _upscaledImage);

    Magick::Image img;
    img.read(outputPath);
    img.density("300x300");
    img.write(outputPath);
    std::cout << "Upscaled Image Size: " << _upscaledImage.cols << " x " << _upscaledImage.rows << std::endl;
    std::cout << "Upscaled size in inches: " << (_upscaledImage.cols / 300.0) << " x " << (_upscaledImage.rows / 300.0) << std::endl;

    return 0;
}