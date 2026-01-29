/*
 * Name: Akash Shridhar Shetty, Skandhan Madhusudhana
 * Date: January 2025
 * File: filter.h
 *
 * Purpose:
 * Header file containing function prototypes for various image filtering operations
 * including greyscale conversion, sepia tone, Gaussian blur, Sobel edge detection,
 * gradient magnitude, color quantization, and custom creative effects.
 */

#ifndef FILTER_H
#define FILTER_H

#include <opencv2/opencv.hpp>

/**
 * Custom greyscale function that converts a color image to greyscale
 */
int greyscale(cv::Mat &src, cv::Mat &dst);

/**
 * Sepia Tone Filter
 * Applies a matrix transformation to give an antique look
 */
int sepia(cv::Mat &src, cv::Mat &dst);

/**
 * 5x5 Gaussian Blur Filter (Version 1 - Naive Implementation)
 * Applies a 5x5 Gaussian blur using integer approximation
 */
int blur5x5_1(cv::Mat &src, cv::Mat &dst);

/**
 * 5x5 Gaussian Blur Filter (Version 2 - Optimized with Separable Filters)
 * Applies a 5x5 Gaussian blur using separable 1x5 filters for better performance
 */
int blur5x5_2(cv::Mat &src, cv::Mat &dst);

/**
 * 3x3 Sobel X Filter - detects vertical edges (positive right)
 * Output is CV_16SC3 (signed short) to handle negative gradient values
 */
int sobelX3x3(cv::Mat &src, cv::Mat &dst);

/**
 * 3x3 Sobel Y Filter - detects horizontal edges (positive up)
 * Output is CV_16SC3 (signed short) to handle negative gradient values
 */
int sobelY3x3(cv::Mat &src, cv::Mat &dst);

/**
 * Gradient Magnitude - computes magnitude from Sobel X and Y gradients
 * Combines X and Y gradients using Euclidean distance
 */
int magnitude(cv::Mat &sx, cv::Mat &sy, cv::Mat &dst);

/**
 * Blur and Quantize - blurs image then reduces to fixed color levels
 * Creates a posterized/cartoon effect
 */
int blurQuantize(cv::Mat &src, cv::Mat &dst, int levels);

/**
 * Negative Filter - inverts all color channels
 * Creates photographic negative effect
 */
int negative(cv::Mat &src, cv::Mat &dst);

/**
 * Face Blur-Quantize Filter
 * Applies blur+quantize to detected faces, greyscale to background
 */
int faceBlurQuantize(cv::Mat &src, cv::Mat &dst, std::vector<cv::Rect> &faces, int levels);

/**
 * Keep Red Filter
 * Preserves red-dominant pixels in color, converts rest to greyscale
 */
int keepRed(cv::Mat &src, cv::Mat &dst);

#endif