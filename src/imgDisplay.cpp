/*
 * Name: Akash Shridhar Shetty, Skandhan Madhusudhana
 * Date: January 2025
 * File: imgDisplay.cpp
 *
 * Purpose:
 * Image display program that loads an image from file and displays it in a window.
 * Supports keyboard controls for fullscreen toggle and program exit.
 */

#include <iostream>
#include <string>
#include <opencv2/opencv.hpp>

/**
 * Main Function - entry point for image display application
 * @param argc Number of command-line arguments
 * @param argv Array of command-line argument strings
 * @return int 0 on successful execution, -1 if image fails to load
 * Implementation details:
 * What it does:
    - Loads image from file path (default or command-line argument)
    - Creates resizable window and displays the image
    - Handles keyboard input: 'q' to quit, 'f' to toggle fullscreen
    - Destroys all windows on exit

   Example:
    - Run with default image: ./imgDisplay
    - Run with custom image: ./imgDisplay data/myimage.jpg
 */
int main(int argc, char *argv[])
{
    // Default image path
    std::string imagePath = "data/test.jpg";

    // Override default if argument provided
    if (argc > 1)
    {
        imagePath = argv[1];
    }

    // Load the image from specified path
    cv::Mat src;
    src = cv::imread(imagePath);

    // Check if image loaded successfully
    if (src.empty())
    {
        std::cout << "Error: Could not open or find the image at " << imagePath << std::endl;
        return -1;
    }

    // Create resizable window and display image
    cv::namedWindow("Task 1: Image Display", cv::WINDOW_NORMAL);
    cv::imshow("Task 1: Image Display", src);

    // Track fullscreen state
    bool isFullscreen = false;

    // Display instructions
    std::cout << "Image loaded! Press 'q' to quit or 'f' to toggle fullscreen." << std::endl;

    // Main loop - handle keyboard input
    while (true)
    {
        char key = cv::waitKey(0);

        if (key == 'q')
        {
            // Quit program
            break;
        }
        else if (key == 'f')
        {
            // Toggle fullscreen mode
            isFullscreen = !isFullscreen;
            if (isFullscreen)
            {
                cv::setWindowProperty("Task 1: Image Display", cv::WND_PROP_FULLSCREEN, cv::WINDOW_FULLSCREEN);
                std::cout << "FULLSCREEN MODE ON" << std::endl;
            }
            else
            {
                cv::setWindowProperty("Task 1: Image Display", cv::WND_PROP_FULLSCREEN, cv::WINDOW_NORMAL);
                std::cout << "FULLSCREEN MODE OFF" << std::endl;
            }
        }
    }

    // Cleanup
    cv::destroyAllWindows();
    return 0;
}