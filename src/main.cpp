#include <cstdio>
#include <iostream>
#include <opencv2/core/mat.hpp>
#include <opencv2/core/types.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <opencv2/videoio.hpp>
#include <ostream>
#include <string>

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
    
        // creating named window 
        cv::namedWindow("Frame",cv::WINDOW_NORMAL);
        
        //resizeWindow 
        cv::Size new_size = cv::Size(1080,1080);

        cv::resizeWindow("Frame", new_size); 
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
          int key = cv::waitKey(20);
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

//getting codec name
std::string getCodecName(double fourcc) {
    int code = static_cast<int>(fourcc);
    
    // Extract the four 8-bit characters from the integer
    char fourcc_str[] = {
        static_cast<char>(code & 0xFF),
        static_cast<char>((code >> 8) & 0xFF),
        static_cast<char>((code >> 16) & 0xFF), // Fixed static_cast<char> here
        static_cast<char>((code >> 24) & 0xFF),
        '\0' // Null terminator
    };
    
    return std::string(fourcc_str);
}


//saving video
int save_video()
{
    cv::VideoCapture videoCapture("lib/vid/F1_1080_1920_60fps.mp4");
    double fourcc = videoCapture.get(cv::CAP_PROP_FOURCC);
    
    // Convert to a readable string
    std::string codecStr = getCodecName(fourcc);

    std::cout << "Codec integer value: " << static_cast<int>(fourcc) << std::endl;
    std::cout << "Codec FourCC identifier: " << codecStr << std::endl;    
    
    int fourcc_new = cv::VideoWriter::fourcc('h', 'v', 'c', '1');

    cv::Size new_size(270, 480);

    cv::VideoWriter writer = cv::VideoWriter("lib/vid/F1_270_480_30fps_h265.mp4", fourcc_new, 30, new_size);
  
    while (videoCapture.isOpened())
        {
          // Initialise frame matrix
          cv::Mat frame;
          cv::Mat new_frame;

            // Initialize a boolean to check if frames are there or not
          bool isSuccess = videoCapture.read(frame);
          // If frames are present, show it
          int frame_counter = 0; 
          if(isSuccess == true)
          {
            if(frame_counter % 2 == 0){
                //display frames
                cv::resize(frame, new_frame, new_size);
                writer.write(new_frame);
                frame_counter++; 
            }
          }
     
          // If frames are not there, close it
          if (isSuccess == false)
          {
            std::cout << "end of video" << std::endl;
            break;
          }
        }
    
    videoCapture.release(); 
    writer.release();
    return 1;
}

//cropping video
int crop_video()
{
    cv::VideoCapture videoCapture("lib/vid/F1_1080_1920_60fps.mp4");
    
    cv::Mat mat;
   
    int fourcc_new = cv::VideoWriter::fourcc('h', 'v', 'c', '1');

    cv::Size new_size(200, 200);

    cv::VideoWriter writer = cv::VideoWriter("lib/vid/F1_200_200_60fps_h265_Cropped.mp4", fourcc_new, 60, new_size);
    
    
    while(videoCapture.isOpened()) {
        bool successRead = videoCapture.read(mat);
        if(successRead == true){

            cv::Mat matNew = mat(cv::Range(1050,1250),cv::Range(550,750));      
            writer.write(matNew);   
        } 
        if (successRead== false)
        {
          std::cout << "end of video" << std::endl;
          break;
        }
    }
    videoCapture.release();
    writer.release();
    return 1;
}


//rotation 
int rotate_video()
{
    cv::VideoCapture videoCapture("lib/vid/F1_270_480_60fps_h265.mp4");
    int fourcc_new = cv::VideoWriter::fourcc('h', 'v', 'c', '1');
    //cv::Size size(videoCapture.get(cv::CAP_PROP_FRAME_WIDTH), videoCapture.get(cv::CAP_PROP_FRAME_HEIGHT));
     
    cv::Size size = cv::Size(270, 480);
    cv::VideoWriter writer = cv::VideoWriter("lib/vid/F1_270_480_60fps_h265_Rotated_non_stop.mp4",
            fourcc_new, 60, size);

    double angle = 45.0;
    cv::Mat matrix;
    
    while(videoCapture.isOpened()) {
        bool success = videoCapture.read(matrix);
        cv::Point2f center((matrix.cols - 1) / 2.0, (matrix.rows - 1) / 2.0);
        
        if(success == true) {
            cv::Mat rotation_matrix = cv::getRotationMatrix2D(center, angle, 1.0);
            cv::Mat rotated_image;
            cv::warpAffine(matrix, rotated_image, rotation_matrix, matrix.size());
            angle++;
            //imshow("Rotated image", rotated_image);
            writer.write(rotated_image);        
        }
        if (success == false)
        {
          std::cout << "end of video" << std::endl;
          break;
        }
    }
    videoCapture.release();
    writer.release();
    //cv::destroyAllWindows();
    return 1;
}

//drow on image
int draw_on_video()
{
    cv::VideoCapture videoCapture("lib/vid/F1_1080_1920_60fps.mp4");
    int fourcc_new = cv::VideoWriter::fourcc('h', 'v', 'c', '1');
    cv::Size size = cv::Size(270, 480);

    cv::VideoWriter writer = cv::VideoWriter("lib/vid/F1_270_480_60fps_h265_draw.mp4",
            fourcc_new, 60, size);
    
    while(videoCapture.isOpened()) {
        cv::Mat matrix;
        bool success = videoCapture.read(matrix);
        if(success == true) {
            cv::Mat drawMatrix = matrix.clone();
            cv::resize(matrix, drawMatrix , size); 
            cv::Point pointA(100, 100);
            cv::Point pointB(400, 400);
            cv::rectangle(drawMatrix, pointA, pointB, cv::Scalar(255, 0, 255),
                    5, 8, 0);
            writer.write(drawMatrix); 
        } else {
            std::cout << "end of video" << std::endl;
            break;
        }
    }
    return 1;
}


int main(void)
{
//    open_image();
//    open_video(); 
//    save_video();
//    crop_video();    
//    rotate_video(); 
    draw_on_video();
    return 0;
}










