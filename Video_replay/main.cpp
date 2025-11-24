#include <iostream>
#include <opencv2/opencv.hpp>
#include <opencv2/core/core.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <vector>
using namespace std;
using namespace cv;

class CircularBuffer{
private:
    vector<cv::Mat> frames;
    int head = 0;
    int tail = 0;
    int size = 0;
    int capacity;
    
public:
    CircularBuffer(int cap) : frames(cap) , capacity(cap) {}

    void AddFrame(const cv::Mat& frame){
        frames[head] = frame.clone();
        head = (head + 1) % capacity;
        if(size < capacity ){
            size++;
        }
        else{
            tail = (tail + 1) % capacity;
        }

    };
    cv::Mat GetFrame(){
        if (size == 0){
            return cv::Mat();

        }
        else{
            cv::Mat output = frames[tail];
            tail = (tail + 1) % capacity;
            size--;
            return output;
        }
        
        
    }

    int GetHead() const { return head; }
    int GetCapacity() const { return capacity; }
    int GetSize() const { return size; }
    int GetTail() const { return tail; }

    const std::vector<cv::Mat>& GetFrames() const { return frames; }      
};

void PauseVid(cv::Mat& currentFrame){
    while(true){
        cv::imshow("video", currentFrame);
        int key = cv::waitKey(30);
        if(key == 'p')break;
        if(key == 'q')exit(0);

    }
}

void ReplayVid(CircularBuffer& buffer, double FPS) {
    int replayFrames = static_cast<int>(FPS * 5); 
    replayFrames = std::min(replayFrames, buffer.GetSize()); 

    int startIndex = (buffer.GetHead() - replayFrames + buffer.GetCapacity()) % buffer.GetCapacity();

    for (int i = 0; i < replayFrames; i++) {
        int index = (startIndex + i) % buffer.GetCapacity();
        const cv::Mat& frame = buffer.GetFrames()[index];

        if (frame.empty()) continue;

        cv::imshow("video", frame);
        int key = cv::waitKey(1000.0 / FPS);
        if (key == 'q') exit(0);
        if (key == 'p') break;
    }
}



void QuitVid(){
    cv::destroyAllWindows();
    exit(0);

}

int main(){
    cv::VideoCapture cap("855432-hd_1840_1034_25fps (1).mp4");

    if(!cap.isOpened()){
        std::cerr << "Error: Could not open the video capture device or file." << std::endl;
        return -1;
    }

    double FPS;
    // int totalFrames = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_COUNT));
    FPS = cap.get((CAP_PROP_FPS));
    // double DurationInSeconds = totalFrames/ FPS;
    // int seconds = static_cast<int>(DurationInSeconds) / 60;



    // std::cout << "The total number of frames in the video is: " << totalFrames << endl;
    // std::cout<< "The video runs at " << FPS << " Per Second"<< endl;
    // std::cout<< "Total duration of the video in seconds: " << seconds<< endl;

    cv::Mat frame;
    CircularBuffer buffer(150);

    while(true){
        cap>> frame;
        if(frame.empty()) break;

        buffer.AddFrame(frame);
        cv::imshow("video", frame);
        int key = cv::waitKey(25);
        if(key != -1) std::cout << "Key pressed: " << key << std::endl;

        switch(key){
            case 'p':
               PauseVid(frame);
               break;
            case 'r':
               ReplayVid(buffer, FPS);
               break;
            case 'q':
               QuitVid();
               break;
            default:
               break;

        }


        
    }


}