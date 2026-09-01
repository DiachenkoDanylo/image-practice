#include <iostream>
#include <opencv2/opencv.hpp>
#include <opencv2/videoio.hpp>
#include <ostream>

#include "image_processor.hpp"

//Image Opening
int open_image()
{
    cv::Mat image = cv::imread("image.jpg",0);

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
    cv::imshow("Grayscale Image", image);
    cv::waitKey(0);
    std::cout << "Image rotated and saved to output.jpg\n";
    return 0;
}

//Video Opening
int open_video()
{
    cv::VideoCapture vid_capture("lib/vid/F1_1080_1920_60fps.mp4");

    if(!vid_capture.isOpened()) {
        std::cout << "Eror while opening video" << std::endl;
    }
    else
        {
          // Obtain fps and frame count by get() method and print
          // You can replace 5 with CAP_PROP_FPS as well, they are enumerations
          int fps = vid_capture.get(5);
          std::cout << "Frames per second :" << fps;
     
          // Obtain frame_count using opencv built in frame count reading method
          // You can replace 7 with CAP_PROP_FRAME_COUNT as well, they are enumerations
          int frame_count = vid_capture.get(7);
          std::cout << "  Frame count :" << frame_count;
        }
     
     
        // Read the frames to the last frame
        while (vid_capture.isOpened())
        {
          // Initialise frame matrix
          cv::Mat frame;
     
            // Initialize a boolean to check if frames are there or not
          bool isSuccess = vid_capture.read(frame);
          // If frames are present, show it
          if(isSuccess == true)
          {
            //display frames
            imshow("Frame", frame);
          }
     
          // If frames are not there, close it
          if (isSuccess == false)
          {
            std::cout << "Video camera is disconnected" << std::endl;
            break;
          }
           
          //wait 20 ms between successive frames and break the loop if key q is pressed
          int key = cv::waitKey(1);
          if (key == 'q')
          {
              std::cout << "q key is pressed by the user. Stopping the video" << std::endl;
            break;
          }
     
     
        }
        // Release the video capture object
        vid_capture.release();
        cv::destroyAllWindows();
        return 0;
}

int main(void)
{
//    open_image();
    open_video(); 
    return 0;
}
