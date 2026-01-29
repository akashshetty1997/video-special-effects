/*
 * Name: Akash Shridhar Shetty, Skandhan Madhusudhana
 * Date: January 2025
 * File: vidDisplay.cpp
 *
 * Purpose:
 * Video display program with multiple filter modes for real-time video processing.
 * Captures live video from webcam and applies various filters including greyscale,
 * sepia tone, Gaussian blur, Sobel edge detection, gradient magnitude, blur quantize,
 * face detection, depth estimation, and custom creative effects.
 */

#include <iostream>
#include <string>
#include <fstream>
#include <opencv2/opencv.hpp>
#include "filter.h"
#include "faceDetect.h"
#include "DA2Network.hpp"

/**
 * Display Controls - prints available keyboard controls to console
 * @return void
 * Implementation details:
 * What it does:
    - Outputs a formatted list of all available filter modes and controls
    - Shows key bindings for each filter ('n', 'g', 'h', etc.)
    - Includes utility controls for face detection toggle, save, and quit
 */
void displayControls()
{
    std::cout << "\n=== Video Filter Controls ===" << std::endl;
    std::cout << "  'n' - Normal color mode" << std::endl;
    std::cout << "  'g' - OpenCV greyscale" << std::endl;
    std::cout << "  'h' - Custom greyscale" << std::endl;
    std::cout << "  'p' - Sepia tone" << std::endl;
    std::cout << "  'b' - Blur (5x5 Gaussian)" << std::endl;
    std::cout << "  'x' - Sobel X (vertical edges)" << std::endl;
    std::cout << "  'y' - Sobel Y (horizontal edges)" << std::endl;
    std::cout << "  'm' - Gradient magnitude" << std::endl;
    std::cout << "  'l' - Blur quantize (cartoon effect)" << std::endl;
    std::cout << "  'd' - Depth visualization" << std::endl;
    std::cout << "  'f' - Toggle face detection" << std::endl;
    std::cout << "  'k' - Negative (color inversion)" << std::endl;
    std::cout << "  'e' - Keep Green (selective color)" << std::endl;
    std::cout << "  'r' - Depth-based focus (creative)" << std::endl;
    std::cout << "  'c' - Face blur-quantize, grey background" << std::endl;
    std::cout << "  's' - Save screenshot" << std::endl;
    std::cout << "  'q' - Quit" << std::endl;
    std::cout << "============================\n"
              << std::endl;
}

/**
 * Apply Filter - applies the selected filter effect to a video frame
 * @param filterMode Character key indicating which filter to apply
 * @param frame Input video frame (cv::Mat, BGR format)
 * @param filteredFrame Output filtered frame (cv::Mat)
 * @param da_net Pointer to Depth Anything V2 network (can be nullptr)
 * @param depthMap Output depth map for depth-based filters (cv::Mat)
 * @return void
 * Implementation details:
 * What it does:
    - Uses switch statement to select appropriate filter based on key
    - Handles 14 different filter modes including normal, greyscale, sepia, blur, etc.
    - For depth modes ('d', 'r'), checks if da_net is valid before processing
    - Converts Sobel outputs using convertScaleAbs for display

   Example:
    - filterMode = 'p' applies sepia tone transformation
    - filterMode = 'm' computes gradient magnitude from Sobel X and Y
    - filterMode = 'd' generates depth visualization with INFERNO colormap
 */
void applyFilter(char filterMode, cv::Mat &frame, cv::Mat &filteredFrame,
                 DA2Network *da_net, cv::Mat &depthMap)
{
    switch (filterMode)
    {
    case 'g':
    {
        // OpenCV greyscale conversion
        cv::Mat grey;
        cv::cvtColor(frame, grey, cv::COLOR_BGR2GRAY);
        cv::cvtColor(grey, filteredFrame, cv::COLOR_GRAY2BGR);
        break;
    }
    case 'h':
        // Custom greyscale using channel averaging
        greyscale(frame, filteredFrame);
        break;
    case 'p':
        // Sepia tone vintage effect
        sepia(frame, filteredFrame);
        break;
    case 'b':
        // Gaussian blur using optimized separable filter
        blur5x5_2(frame, filteredFrame);
        break;
    case 'x':
    {
        // Sobel X - vertical edge detection
        cv::Mat sobelOutput;
        sobelX3x3(frame, sobelOutput);
        cv::convertScaleAbs(sobelOutput, filteredFrame);
        break;
    }
    case 'y':
    {
        // Sobel Y - horizontal edge detection
        cv::Mat sobelOutput;
        sobelY3x3(frame, sobelOutput);
        cv::convertScaleAbs(sobelOutput, filteredFrame);
        break;
    }
    case 'm':
    {
        // Gradient magnitude - combined edge detection
        cv::Mat sobelX, sobelY;
        sobelX3x3(frame, sobelX);
        sobelY3x3(frame, sobelY);
        magnitude(sobelX, sobelY, filteredFrame);
        break;
    }
    case 'l':
    {
        // Blur and quantize - cartoon/posterize effect
        blurQuantize(frame, filteredFrame, 10);
        break;
    }
    case 'd':
    {
        // Depth visualization using Depth Anything V2
        if (da_net != nullptr)
        {
            float scale_factor = 256.0 / std::min(frame.rows, frame.cols);
            scale_factor = scale_factor > 1.0 ? 1.0 : scale_factor;

            da_net->set_input(frame, scale_factor);
            da_net->run_network(depthMap, frame.size());

            cv::applyColorMap(depthMap, filteredFrame, cv::COLORMAP_INFERNO);
        }
        else
        {
            filteredFrame = frame;
        }
        break;
    }
    case 'r':
    {
        // Creative depth-based focus effect - blurs background, keeps foreground sharp
        if (da_net != nullptr)
        {
            float scale_factor = 256.0 / std::min(frame.rows, frame.cols);
            scale_factor = scale_factor > 1.0 ? 1.0 : scale_factor;

            da_net->set_input(frame, scale_factor);
            da_net->run_network(depthMap, frame.size());

            // Create heavily blurred version for dramatic effect
            cv::Mat blurred;
            cv::GaussianBlur(frame, blurred, cv::Size(35, 35), 0);

            // Enhance depth map contrast
            cv::Mat enhancedDepth;
            depthMap.convertTo(enhancedDepth, CV_32F);
            cv::normalize(enhancedDepth, enhancedDepth, 0, 255, cv::NORM_MINMAX);

            // Apply power transform for sharper transition
            cv::pow(enhancedDepth / 255.0, 2.0, enhancedDepth);
            enhancedDepth *= 255.0;

            // Blend based on enhanced depth
            filteredFrame = frame.clone();
            for (int i = 0; i < frame.rows; i++)
            {
                for (int j = 0; j < frame.cols; j++)
                {
                    float depth = enhancedDepth.at<float>(i, j);
                    float alpha = depth / 255.0;

                    cv::Vec3b orig = frame.at<cv::Vec3b>(i, j);
                    cv::Vec3b blur = blurred.at<cv::Vec3b>(i, j);

                    filteredFrame.at<cv::Vec3b>(i, j) = cv::Vec3b(
                        alpha * orig[0] + (1 - alpha) * blur[0],
                        alpha * orig[1] + (1 - alpha) * blur[1],
                        alpha * orig[2] + (1 - alpha) * blur[2]);
                }
            }
        }
        else
        {
            filteredFrame = frame;
        }
        break;
    }
    case 'k':
    {
        // Negative filter - color inversion
        negative(frame, filteredFrame);
        break;
    }
    case 'c':
    {
        // Face blur-quantize with greyscale background
        cv::Mat grey;
        cv::cvtColor(frame, grey, cv::COLOR_BGR2GRAY);

        std::vector<cv::Rect> faces;
        detectFaces(grey, faces);

        faceBlurQuantize(frame, filteredFrame, faces, 10);
        break;
    }
    case 'e':
    {
        // Keep red - selective color preservation
        keepRed(frame, filteredFrame);
        break;
    }
    case 'n':
    default:
        // Normal mode - no filter applied
        filteredFrame = frame;
        break;
    }
}

/**
 * Get Filter Name - returns short filename-safe name for a filter mode
 * @param filterMode Character key for the current filter
 * @return std::string Short name suitable for filenames
 * Implementation details:
 * What it does:
    - Maps filter mode characters to descriptive string names
    - Names are lowercase with underscores, suitable for file naming
    - Used when saving screenshots to create meaningful filenames

   Example:
    - filterMode = 'g' returns "grey_opencv"
    - filterMode = 'm' returns "magnitude"
    - filterMode = 'r' returns "depth_focus"
 */
std::string getFilterName(char filterMode)
{
    switch (filterMode)
    {
    case 'g':
        return "grey_opencv";
    case 'h':
        return "grey_custom";
    case 'p':
        return "sepia";
    case 'b':
        return "blur";
    case 'x':
        return "sobelX";
    case 'y':
        return "sobelY";
    case 'm':
        return "magnitude";
    case 'l':
        return "blurQuantize";
    case 'd':
        return "depth";
    case 'r':
        return "depth_focus";
    case 'k':
        return "negative";
    case 'e':
        return "keepRed";
    case 'c':
        return "face_blur_quantize";
    case 'n':
    default:
        return "normal";
    }
}

/**
 * Save Screenshot - saves current filtered frame to disk as JPEG
 * @param filterMode Current filter mode character
 * @param frame The filtered frame to save (cv::Mat)
 * @param screenshotCount Reference to counter for unique filenames
 * @param faceDetectOn Boolean indicating if face detection overlay is active
 * @return void
 * Implementation details:
 * What it does:
    - Constructs filename from filter name, face detection status, and counter
    - Saves to data/ directory as JPEG format
    - Increments screenshot counter for unique filenames
    - Prints confirmation message to console

   Example:
    - Filter 'p' with faces off, count 0: "data/screenshot_sepia_0.jpg"
    - Filter 'm' with faces on, count 3: "data/screenshot_magnitude_faces_3.jpg"
 */
void saveScreenshot(char filterMode, cv::Mat &frame, int &screenshotCount, bool faceDetectOn)
{
    std::string modeName = getFilterName(filterMode);
    if (faceDetectOn)
    {
        modeName += "_faces";
    }
    std::string filename = "data/screenshot_" + modeName + "_" +
                           std::to_string(screenshotCount) + ".jpg";

    cv::imwrite(filename, frame);
    std::cout << "Saved " << filename << std::endl;
    screenshotCount++;
}

/**
 * Get Mode Description - returns human-readable description for display
 * @param filterMode Character key for the current filter
 * @return std::string Human-readable filter description
 * Implementation details:
 * What it does:
    - Maps filter mode characters to full descriptive names
    - Names include additional context (e.g., "Vertical Edges" for Sobel X)
    - Used for console output when user changes modes

   Example:
    - filterMode = 'x' returns "Sobel X (Vertical Edges)"
    - filterMode = 'l' returns "Blur Quantize (Cartoon Effect)"
 */
std::string getModeDescription(char filterMode)
{
    switch (filterMode)
    {
    case 'g':
        return "OpenCV Greyscale";
    case 'h':
        return "Custom Greyscale";
    case 'p':
        return "Sepia Tone";
    case 'b':
        return "Blur (5x5 Gaussian)";
    case 'x':
        return "Sobel X (Vertical Edges)";
    case 'y':
        return "Sobel Y (Horizontal Edges)";
    case 'm':
        return "Gradient Magnitude";
    case 'l':
        return "Blur Quantize (Cartoon Effect)";
    case 'd':
        return "Depth Visualization";
    case 'r':
        return "Depth-Based Focus Effect";
    case 'k':
        return "Negative (Color Inversion)";
    case 'n':
        return "Normal Color";
    case 'e':
        return "Keep Red (Selective Color)";
    case 'c':
        return "Face Blur-Quantize";
    default:
        return "Unknown";
    }
}

/**
 * Handle Key Press - processes keyboard input and updates application state
 * @param key Character from keyboard input
 * @param filterMode Reference to current filter mode (modified if changed)
 * @param faceDetectOn Reference to face detection toggle state
 * @return bool True to continue running, false to quit application
 * Implementation details:
 * What it does:
    - Checks if key is 'q' to signal quit (returns false)
    - Toggles face detection on/off for 'f' key
    - Updates filter mode for valid filter keys
    - Prints status messages to console for mode changes

   Example:
    - key = 'q' returns false (quit signal)
    - key = 'f' toggles faceDetectOn and returns true
    - key = 'p' sets filterMode to 'p' and returns true
 */
bool handleKeyPress(char key, char &filterMode, bool &faceDetectOn)
{
    switch (key)
    {
    case 'q':
        // Quit application
        return false;
    case 'f':
        // Toggle face detection overlay
        faceDetectOn = !faceDetectOn;
        std::cout << "Face detection: " << (faceDetectOn ? "ON" : "OFF") << std::endl;
        break;
    case 'g':
    case 'h':
    case 'p':
    case 'b':
    case 'x':
    case 'y':
    case 'm':
    case 'l':
    case 'd':
    case 'r':
    case 'k':
    case 'c':
    case 'e':
    case 'n':
        // Change filter mode
        filterMode = key;
        std::cout << "Mode: " << getModeDescription(filterMode) << std::endl;
        break;
    }
    return true;
}

/**
 * Main Function - entry point for video filter application
 * @param argc Argument count (unused)
 * @param argv Argument vector (unused)
 * @return int 0 on successful exit, -1 on error
 * Implementation details:
 * What it does:
    - Opens default webcam (device 0) for video capture
    - Initializes Depth Anything V2 neural network for depth estimation
    - Creates OpenCV window for video display
    - Runs main loop: capture frame, apply filter, detect faces, display, handle input
    - Handles cleanup of dynamically allocated network on exit

   Main loop flow:
    1. Capture frame from webcam
    2. Apply current filter to frame
    3. If face detection on, detect and draw face boxes
    4. Display filtered frame in window
    5. Check for keyboard input (filter change, save, quit)
 */
int main(int argc, char *argv[])
{
    // Open video capture device (default webcam)
    cv::VideoCapture cap(0);
    if (!cap.isOpened())
    {
        std::cout << "Error: Unable to open video device" << std::endl;
        return -1;
    }

    // Create display window
    cv::namedWindow("Video", 1);

    // Initialize Depth Anything V2 network
    DA2Network *da_net = nullptr;
    try
    {
        da_net = new DA2Network("data/model_fp16.onnx");
        std::cout << "✓ Depth Anything V2 network loaded successfully!" << std::endl;
    }
    catch (const Ort::Exception &e)
    {
        std::cout << "⚠ Warning: Could not load DA2 network" << std::endl;
        std::cout << "ONNX Error: " << e.what() << std::endl;
        std::cout << "Depth modes ('d' and 'r') will not be available." << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << "⚠ Warning: Could not load DA2 network: " << e.what() << std::endl;
        std::cout << "Depth modes ('d' and 'r') will not be available." << std::endl;
    }
    catch (...)
    {
        std::cout << "⚠ Warning: Could not load DA2 network (unknown error)" << std::endl;
        std::cout << "Depth modes ('d' and 'r') will not be available." << std::endl;
    }

    // Initialize state variables
    cv::Mat frame;
    cv::Mat filteredFrame;
    cv::Mat greyFrame;
    cv::Mat depthMap;
    std::vector<cv::Rect> faces;
    char filterMode = 'n';
    bool faceDetectOn = false;
    int screenshotCount = 0;

    // Display available controls
    std::cout << "Video started!" << std::endl;
    displayControls();

    // Main video processing loop
    while (true)
    {
        // Capture frame from webcam
        cap >> frame;
        if (frame.empty())
        {
            std::cout << "Frame is empty" << std::endl;
            break;
        }

        // Apply current filter effect
        try
        {
            applyFilter(filterMode, frame, filteredFrame, da_net, depthMap);
        }
        catch (const std::exception &e)
        {
            std::cout << "Error in filter: " << e.what() << std::endl;
            filteredFrame = frame;
        }

        // Face detection overlay (if enabled)
        if (faceDetectOn)
        {
            cv::cvtColor(frame, greyFrame, cv::COLOR_BGR2GRAY);
            detectFaces(greyFrame, faces);
            drawBoxes(filteredFrame, faces);
        }

        // Display processed frame
        cv::imshow("Video", filteredFrame);

        // Handle keyboard input
        char key = cv::waitKey(10);

        if (key == 's')
        {
            saveScreenshot(filterMode, filteredFrame, screenshotCount, faceDetectOn);
        }
        else if (key != -1)
        {
            if (!handleKeyPress(key, filterMode, faceDetectOn))
            {
                break;
            }
        }
    }

    // Cleanup dynamically allocated network
    if (da_net != nullptr)
    {
        delete da_net;
    }

    return 0;
}