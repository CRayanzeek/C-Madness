#include <iostream>
#include <opencv2/opencv.hpp>
#include <opencv2/core/core.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <stdio.h>
#include <chrono>
#include <thread>

using namespace std;
using namespace cv;

char PixilToASCII(int pixel_intensity);

int main(){
    string video_path = "855432-hd_1840_1034_25fps.mp4";//C:/Users/Chris/C++ Projects/Video-to-ascii/855432-hd_1840_1034_25fps.mp4 , C:/Users/Chris/C++ Projects/Video-to-ascii/test_vid.mp4,
    VideoCapture cap(video_path);


    double fps = cap.get((CAP_PROP_FPS));

    cout<< fps << endl;

    int frame_duration_ms = 1000 / fps;
    int width = 150;
    int height = 50;

    int frame_width = cap.get(CAP_PROP_FRAME_WIDTH);
    int frame_height = cap.get(CAP_PROP_FRAME_HEIGHT);


    Mat frame, gray_frame, resized_frame;

    height = (width * frame_height/ frame_width) * 0.4019; // new dynamic values for height 

    while(true){
        cap >> frame;
        if(frame.empty())
           break;
        
        cv::cvtColor(frame, gray_frame ,cv::COLOR_BGR2GRAY);

        resize(gray_frame, resized_frame,  Size(width, height), 0, 0, INTER_CUBIC);

        string ascii_frame;
        for(int i = 0; i < height; i++){

            for(int j = 0; j < width; j++){
                ascii_frame  += PixilToASCII(resized_frame.at<uchar>(i, j));
            }
            ascii_frame += '\n';

        }

        system("cls");
        cout << ascii_frame;
        std::this_thread::sleep_for(std::chrono::milliseconds(frame_duration_ms));

    }

    return 0;
}

// char PixilToASCII(int pixel_intensity){
//     const string ASCII_CHARS = "@%#+=-. ";
//     string s = string(1, ASCII_CHARS[pixel_intensity * ASCII_CHARS.length()/ 256]);



//     return s;
// }

char PixilToASCII(int pixel_intensity){
    const string ASCII_CHARS = "@%#+=-. ";
    // const string ASCII_CHARS = " .-=+#%@";

    int index = pixel_intensity * (ASCII_CHARS.length() - 1) / 255;
    return ASCII_CHARS[index];
}



