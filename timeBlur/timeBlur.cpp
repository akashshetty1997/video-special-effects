/*
  Bruce A. Maxwell
  Spring 2024
  CS 5330 Computer Vision

  Example of how to time an image processing task.

  Program takes a path to an image on the command line

  Modified by: Akash Shetty
  Date: January 2025
*/

#include <cstdio>
#include <cstring>
#include <cmath>
#include <sys/time.h>
#include "opencv2/opencv.hpp"

// Include filter functions
#include "../include/filter.h"

// Returns a double which gives time in seconds
double getTime()
{
    struct timeval cur;
    gettimeofday(&cur, NULL);
    return (cur.tv_sec + cur.tv_usec / 1000000.0);
}

int main(int argc, char *argv[])
{
    cv::Mat src;
    cv::Mat dst;
    char filename[256];

    // Check if user provided a filename
    if (argc < 2)
    {
        printf("Usage %s <image filename>\n", argv[0]);
        exit(-1);
    }
    strcpy(filename, argv[1]);

    // Read the image
    src = cv::imread(filename);

    // Test if the read was successful
    if (src.data == NULL)
    {
        printf("Unable to read image %s\n", filename);
        exit(-1);
    }

    printf("Image loaded: %dx%d\n", src.cols, src.rows);

    const int Ntimes = 10;

    //////////////////////////////
    // Set up the timing for version 1
    printf("\nTesting blur5x5_1 (naive implementation)...\n");
    double startTime = getTime();

    // Execute the filter on the original image multiple times
    for (int i = 0; i < Ntimes; i++)
    {
        blur5x5_1(src, dst);
    }

    // End the timing
    double endTime = getTime();

    // Compute the time per image
    double difference1 = (endTime - startTime) / Ntimes;

    // Print the results
    printf("Time per image (1): %.4lf seconds\n", difference1);
    printf("Frames per second: %.2lf fps\n", 1.0 / difference1);

    //////////////////////////////
    // Set up the timing for version 2
    printf("\nTesting blur5x5_2 (optimized with separable filters)...\n");
    startTime = getTime();

    // Execute the filter on the original image multiple times
    for (int i = 0; i < Ntimes; i++)
    {
        blur5x5_2(src, dst);
    }

    // End the timing
    endTime = getTime();

    // Compute the time per image
    double difference2 = (endTime - startTime) / Ntimes;

    // Print the results
    printf("Time per image (2): %.4lf seconds\n", difference2);
    printf("Frames per second: %.2lf fps\n", 1.0 / difference2);

    // Calculate speedup
    double speedup = difference1 / difference2;
    printf("\n=== Performance Comparison ===\n");
    printf("Speedup: %.2fx faster\n", speedup);
    printf("Time reduction: %.1f%%\n", (1.0 - difference2 / difference1) * 100);

    // Terminate the program
    printf("\nTerminating\n");

    return 0;
}