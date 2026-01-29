/*
 * Name: Akash Shridhar Shetty, Skandhan Madhusudhana
 * Date: January 2025
 * File: filter.cpp
 *
 * Purpose:
 * Implementation of various image filtering functions including greyscale conversion,
 * sepia tone, Gaussian blur, Sobel edge detection, gradient magnitude computation,
 * color quantization, and custom creative effects for real-time video processing.
 */

#include "filter.h"

/**
 * Custom greyscale function that converts a color image to greyscale
 * by averaging the B, G, R channels for each pixel.
 * @param src Source color image (cv::Mat)
 * @param dst Destination greyscale image (cv::Mat)
 * @return 0 on success, -1 if source is empty
 * Implementation details:
 * What it does:
    - Takes the Blue, Green, and Red values from each pixel
    - Adds them together: `B + G + R`
    - Divides by 3 to get the average
    - Assigns this average to all three channels (making it grey)

   Example:
    - Pixel has `B=120, G=150, R=90`
    - Sum = 120 + 150 + 90 = 360
    - Grey = 360 / 3 = 120
    - Result: `(120, 120, 120)` - a grey pixel
 */
int greyscale(cv::Mat &src, cv::Mat &dst)
{
    // Check if source is empty
    if (src.empty())
    {
        return -1;
    }

    // Create destination with same size and type
    dst.create(src.size(), src.type());

    // Loop through each pixel
    for (int i = 0; i < src.rows; i++)
    {
        cv::Vec3b *ptr = src.ptr<cv::Vec3b>(i);
        cv::Vec3b *dptr = dst.ptr<cv::Vec3b>(i);

        for (int j = 0; j < src.cols; j++)
        {
            unsigned char b = ptr[j][0];
            unsigned char g = ptr[j][1];
            unsigned char r = ptr[j][2];

            // Use int to prevent overflow, then cast back
            int sum = (int)b + (int)g + (int)r;
            unsigned char grey = sum / 3;

            dptr[j][0] = grey; // Blue channel
            dptr[j][1] = grey; // Green channel
            dptr[j][2] = grey; // Red channel
        }
    }

    return 0;
}

/**
 * Sepia Tone Filter - applies a matrix transformation to give an antique look
 * @param src Source color image (cv::Mat)
 * @param dst Destination sepia-toned image (cv::Mat)
 * @return 0 on success
 * Implementation details:
 * What it does:
    - For each pixel, applies sepia transformation using weighted coefficients
    - Creates a warm, brownish vintage photo effect
    - Clamps values to maximum of 255 to prevent overflow

   Example:
    - Pixel has `B=100, G=150, R=200`
    - NewR = 0.393*200 + 0.769*150 + 0.189*100 = 197.85
    - NewG = 0.349*200 + 0.686*150 + 0.168*100 = 174.7
    - NewB = 0.272*200 + 0.534*150 + 0.131*100 = 130.3
    - Result: `(130, 174, 197)` after clamping and casting
 */
int sepia(cv::Mat &src, cv::Mat &dst)
{
    // Create destination with same size and type
    dst.create(src.size(), src.type());

    // Loop through each pixel
    for (int i = 0; i < src.rows; i++)
    {
        cv::Vec3b *ptr = src.ptr<cv::Vec3b>(i);
        cv::Vec3b *dptr = dst.ptr<cv::Vec3b>(i);

        for (int j = 0; j < src.cols; j++)
        {
            // Get original colors (stored as Blue, Green, Red)
            float b = ptr[j][0];
            float g = ptr[j][1];
            float r = ptr[j][2];

            // Apply sepia transformation with weighted coefficients
            float newB = 0.272f * r + 0.534f * g + 0.131f * b;
            float newG = 0.349f * r + 0.686f * g + 0.168f * b;
            float newR = 0.393f * r + 0.769f * g + 0.189f * b;

            // Clamp values to maximum of 255 to prevent overflow
            if (newB > 255)
                newB = 255;
            if (newG > 255)
                newG = 255;
            if (newR > 255)
                newR = 255;

            // Assign new sepia-toned values to destination (cast to unsigned char)
            dptr[j][0] = (unsigned char)newB;
            dptr[j][1] = (unsigned char)newG;
            dptr[j][2] = (unsigned char)newR;
        }
    }

    return 0;
}

/**
 * 5x5 Gaussian Blur Filter (Version 1 - Naive Implementation)
 * Applies a 5x5 Gaussian blur using integer approximation
 * @param src Source color image (cv::Mat)
 * @param dst Destination blurred image (cv::Mat)
 * @return 0 on success
 * Implementation details:
 * What it does:
    - Uses a 5x5 Gaussian kernel with integer approximation
    - Kernel: [1 2 4 2 1; 2 4 8 4 2; 4 8 16 8 4; 2 4 8 4 2; 1 2 4 2 1]
    - Sum of kernel values = 100, so we divide by 100 to normalize
    - Blurs each color channel (B, G, R) separately
    - Does not modify outer 2 rows and 2 columns (boundary handling)

   Example:
    - For a pixel at (row, col), multiplies surrounding 5x5 neighborhood by kernel weights
    - Sums weighted values and divides by 100 to get blurred pixel value
    - Applied to all three color channels independently
 */
int blur5x5_1(cv::Mat &src, cv::Mat &dst)
{
    // Copy source to destination to preserve borders
    dst = src.clone();

    // Define 5x5 Gaussian kernel (integer approximation)
    int kernel[5][5] = {
        {1, 2, 4, 2, 1},
        {2, 4, 8, 4, 2},
        {4, 8, 16, 8, 4},
        {2, 4, 8, 4, 2},
        {1, 2, 4, 2, 1}};

    // Sum of all kernel values for normalization
    int kernelSum = 100;

    // Loop through image pixels, skipping outer 2 rows and columns
    for (int i = 2; i < src.rows - 2; i++)
    {
        for (int j = 2; j < src.cols - 2; j++)
        {
            // Accumulators for each channel
            int sumB = 0, sumG = 0, sumR = 0;

            // Apply 5x5 kernel
            for (int ki = -2; ki <= 2; ki++)
            {
                for (int kj = -2; kj <= 2; kj++)
                {
                    // Get pixel value at offset position
                    cv::Vec3b pixel = src.at<cv::Vec3b>(i + ki, j + kj);

                    // Get kernel weight
                    int weight = kernel[ki + 2][kj + 2];

                    // Accumulate weighted values for each channel
                    sumB += pixel[0] * weight;
                    sumG += pixel[1] * weight;
                    sumR += pixel[2] * weight;
                }
            }

            // Normalize by dividing by kernel sum and assign to destination
            dst.at<cv::Vec3b>(i, j)[0] = sumB / kernelSum;
            dst.at<cv::Vec3b>(i, j)[1] = sumG / kernelSum;
            dst.at<cv::Vec3b>(i, j)[2] = sumR / kernelSum;
        }
    }

    return 0;
}

/**
 * 5x5 Gaussian Blur Filter (Version 2 - Optimized with Separable Filters)
 * Applies a 5x5 Gaussian blur using separable 1x5 filters for better performance
 * @param src Source color image (cv::Mat)
 * @param dst Destination blurred image (cv::Mat)
 * @return 0 on success
 * Implementation details:
 * What it does:
    - Uses separable filtering: applies 1x5 horizontal then 5x1 vertical
    - Kernel: [1 2 4 2 1] applied twice (once horizontally, once vertically)
    - Uses pointer access instead of at() method for faster performance
    - Processes each color channel (B, G, R) separately
    - Requires temporary buffer to store intermediate horizontal blur result

   Optimization improvements over blur5x5_1:
    - Separable filters: 10 operations per pixel vs 25 (2.5x reduction)
    - Pointer access: eliminates bounds checking overhead of at()
    - Better cache locality: processes rows sequentially

   Example:
    - Original 5x5 blur: 640×480 × 25 = 7,680,000 operations
    - Separable blur: 640×480 × 10 = 3,072,000 operations (60% reduction)
 */
int blur5x5_2(cv::Mat &src, cv::Mat &dst)
{
    // Create temporary image to store intermediate horizontal blur result
    cv::Mat temp;
    temp.create(src.size(), src.type());

    // 1x5 horizontal and 5x1 vertical kernel
    int kernel[5] = {1, 2, 4, 2, 1};
    int kernelSum = 10; // Sum of kernel for normalization

    // Step 1: Apply horizontal blur (1x5 kernel)
    for (int i = 0; i < src.rows; i++)
    {
        // Get pointers to current row
        cv::Vec3b *srcRow = src.ptr<cv::Vec3b>(i);
        cv::Vec3b *tempRow = temp.ptr<cv::Vec3b>(i);

        // Process each column (skip first 2 and last 2 for boundary)
        for (int j = 2; j < src.cols - 2; j++)
        {
            // Accumulators for each channel
            int sumB = 0, sumG = 0, sumR = 0;

            // Apply 1x5 horizontal kernel
            for (int k = -2; k <= 2; k++)
            {
                cv::Vec3b pixel = srcRow[j + k];
                int weight = kernel[k + 2];

                sumB += pixel[0] * weight;
                sumG += pixel[1] * weight;
                sumR += pixel[2] * weight;
            }

            // Store normalized result in temp image
            tempRow[j][0] = sumB / kernelSum;
            tempRow[j][1] = sumG / kernelSum;
            tempRow[j][2] = sumR / kernelSum;
        }

        // Copy boundary pixels
        for (int j = 0; j < 2; j++)
        {
            tempRow[j] = srcRow[j];
            tempRow[src.cols - 1 - j] = srcRow[src.cols - 1 - j];
        }
    }

    // Step 2: Apply vertical blur (5x1 kernel)
    dst.create(src.size(), src.type());

    for (int i = 2; i < temp.rows - 2; i++)
    {
        cv::Vec3b *dstRow = dst.ptr<cv::Vec3b>(i);

        for (int j = 0; j < temp.cols; j++)
        {
            // Accumulators for each channel
            int sumB = 0, sumG = 0, sumR = 0;

            // Apply 5x1 vertical kernel
            for (int k = -2; k <= 2; k++)
            {
                cv::Vec3b *tempRow = temp.ptr<cv::Vec3b>(i + k);
                cv::Vec3b pixel = tempRow[j];
                int weight = kernel[k + 2];

                sumB += pixel[0] * weight;
                sumG += pixel[1] * weight;
                sumR += pixel[2] * weight;
            }

            // Store normalized result in destination
            dstRow[j][0] = sumB / kernelSum;
            dstRow[j][1] = sumG / kernelSum;
            dstRow[j][2] = sumR / kernelSum;
        }
    }

    // Copy boundary rows
    for (int i = 0; i < 2; i++)
    {
        temp.row(i).copyTo(dst.row(i));
        temp.row(temp.rows - 1 - i).copyTo(dst.row(dst.rows - 1 - i));
    }

    return 0;
}

/**
 * 3x3 Sobel X Filter - detects vertical edges (positive right)
 * @param src Source color image (cv::Mat)
 * @param dst Destination gradient image (cv::Mat, type CV_16SC3)
 * @return 0 on success
 * Implementation details:
 * What it does:
    - Implements 3x3 Sobel X filter as separable 1x3 filters
    - Horizontal: [-1, 0, 1] (derivative)
    - Vertical: [1, 2, 1] (smoothing)
    - Output is signed short (CV_16SC3) to handle negative values
    - Processes each color channel separately
    - Detects vertical edges (changes in horizontal direction)

   Example:
    - Apply [1, 2, 1] vertically first (smooth)
    - Then apply [-1, 0, 1] horizontally (gradient)
    - Result: strong response at vertical edges
 */
int sobelX3x3(cv::Mat &src, cv::Mat &dst)
{
    // Create temporary image to store intermediate vertical smoothing result
    cv::Mat temp;
    temp.create(src.size(), CV_16SC3);

    // Vertical smoothing kernel: [1, 2, 1]
    int vKernel[3] = {1, 2, 1};

    // Horizontal gradient kernel: [-1, 0, 1]
    int hKernel[3] = {-1, 0, 1};

    // Step 1: Apply vertical smoothing [1, 2, 1]
    for (int i = 1; i < src.rows - 1; i++)
    {
        cv::Vec3b *srcRowPrev = src.ptr<cv::Vec3b>(i - 1);
        cv::Vec3b *srcRowCurr = src.ptr<cv::Vec3b>(i);
        cv::Vec3b *srcRowNext = src.ptr<cv::Vec3b>(i + 1);
        cv::Vec3s *tempRow = temp.ptr<cv::Vec3s>(i);

        for (int j = 0; j < src.cols; j++)
        {
            // Apply vertical kernel to each channel
            for (int c = 0; c < 3; c++)
            {
                short sum = vKernel[0] * srcRowPrev[j][c] +
                            vKernel[1] * srcRowCurr[j][c] +
                            vKernel[2] * srcRowNext[j][c];
                tempRow[j][c] = sum / 4; // Normalize by sum of kernel (4)
            }
        }
    }

    // Handle boundary rows (copy from source)
    for (int j = 0; j < src.cols; j++)
    {
        cv::Vec3b *srcTop = src.ptr<cv::Vec3b>(0);
        cv::Vec3b *srcBottom = src.ptr<cv::Vec3b>(src.rows - 1);
        cv::Vec3s *tempTop = temp.ptr<cv::Vec3s>(0);
        cv::Vec3s *tempBottom = temp.ptr<cv::Vec3s>(temp.rows - 1);

        for (int c = 0; c < 3; c++)
        {
            tempTop[j][c] = srcTop[j][c];
            tempBottom[j][c] = srcBottom[j][c];
        }
    }

    // Step 2: Apply horizontal gradient [-1, 0, 1]
    dst.create(src.size(), CV_16SC3);

    for (int i = 0; i < temp.rows; i++)
    {
        cv::Vec3s *tempRow = temp.ptr<cv::Vec3s>(i);
        cv::Vec3s *dstRow = dst.ptr<cv::Vec3s>(i);

        for (int j = 1; j < temp.cols - 1; j++)
        {
            // Apply horizontal gradient kernel to each channel
            for (int c = 0; c < 3; c++)
            {
                short gradient = hKernel[0] * tempRow[j - 1][c] +
                                 hKernel[1] * tempRow[j][c] +
                                 hKernel[2] * tempRow[j + 1][c];
                dstRow[j][c] = gradient;
            }
        }

        // Handle boundary columns
        for (int c = 0; c < 3; c++)
        {
            dstRow[0][c] = 0;
            dstRow[temp.cols - 1][c] = 0;
        }
    }

    return 0;
}

/**
 * 3x3 Sobel Y Filter - detects horizontal edges (positive up)
 * @param src Source color image (cv::Mat)
 * @param dst Destination gradient image (cv::Mat, type CV_16SC3)
 * @return 0 on success
 * Implementation details:
 * What it does:
    - Implements 3x3 Sobel Y filter as separable 1x3 filters
    - Horizontal: [1, 2, 1] (smoothing)
    - Vertical: [1, 0, -1] (derivative, positive up)
    - Output is signed short (CV_16SC3) to handle negative values
    - Processes each color channel separately
    - Detects horizontal edges (changes in vertical direction)

   Example:
    - Apply [1, 2, 1] horizontally first (smooth)
    - Then apply [1, 0, -1] vertically (gradient, positive up)
    - Result: strong response at horizontal edges
 */
int sobelY3x3(cv::Mat &src, cv::Mat &dst)
{
    // Create temporary image to store intermediate horizontal smoothing result
    cv::Mat temp;
    temp.create(src.size(), CV_16SC3);

    // Horizontal smoothing kernel: [1, 2, 1]
    int hKernel[3] = {1, 2, 1};

    // Vertical gradient kernel: [1, 0, -1] (positive up)
    int vKernel[3] = {1, 0, -1};

    // Step 1: Apply horizontal smoothing [1, 2, 1]
    for (int i = 0; i < src.rows; i++)
    {
        cv::Vec3b *srcRow = src.ptr<cv::Vec3b>(i);
        cv::Vec3s *tempRow = temp.ptr<cv::Vec3s>(i);

        for (int j = 1; j < src.cols - 1; j++)
        {
            // Apply horizontal kernel to each channel
            for (int c = 0; c < 3; c++)
            {
                short sum = hKernel[0] * srcRow[j - 1][c] +
                            hKernel[1] * srcRow[j][c] +
                            hKernel[2] * srcRow[j + 1][c];
                tempRow[j][c] = sum / 4; // Normalize by sum of kernel (4)
            }
        }

        // Handle boundary columns
        for (int c = 0; c < 3; c++)
        {
            tempRow[0][c] = srcRow[0][c];
            tempRow[src.cols - 1][c] = srcRow[src.cols - 1][c];
        }
    }

    // Step 2: Apply vertical gradient [1, 0, -1]
    dst.create(src.size(), CV_16SC3);

    for (int i = 1; i < temp.rows - 1; i++)
    {
        cv::Vec3s *tempRowPrev = temp.ptr<cv::Vec3s>(i - 1);
        cv::Vec3s *tempRowCurr = temp.ptr<cv::Vec3s>(i);
        cv::Vec3s *tempRowNext = temp.ptr<cv::Vec3s>(i + 1);
        cv::Vec3s *dstRow = dst.ptr<cv::Vec3s>(i);

        for (int j = 0; j < temp.cols; j++)
        {
            // Apply vertical gradient kernel to each channel
            for (int c = 0; c < 3; c++)
            {
                short gradient = vKernel[0] * tempRowPrev[j][c] +
                                 vKernel[1] * tempRowCurr[j][c] +
                                 vKernel[2] * tempRowNext[j][c];
                dstRow[j][c] = gradient;
            }
        }
    }

    // Handle boundary rows
    for (int j = 0; j < temp.cols; j++)
    {
        cv::Vec3s *dstTop = dst.ptr<cv::Vec3s>(0);
        cv::Vec3s *dstBottom = dst.ptr<cv::Vec3s>(dst.rows - 1);

        for (int c = 0; c < 3; c++)
        {
            dstTop[j][c] = 0;
            dstBottom[j][c] = 0;
        }
    }

    return 0;
}

/**
 * Gradient Magnitude - computes magnitude from Sobel X and Y gradients
 * @param sx Sobel X gradient image (cv::Mat, type CV_16SC3)
 * @param sy Sobel Y gradient image (cv::Mat, type CV_16SC3)
 * @param dst Destination magnitude image (cv::Mat, type CV_8UC3)
 * @return 0 on success
 * Implementation details:
 * What it does:
    - Computes Euclidean distance: magnitude = sqrt(sx² + sy²)
    - Combines X and Y gradients to show overall edge strength
    - Processes each color channel independently
    - Output is unsigned char (CV_8UC3) suitable for display
    - Values are clamped to [0, 255] range

   Example:
    - If sx = 100 and sy = 100 for a pixel
    - magnitude = sqrt(100² + 100²) = sqrt(20000) ≈ 141
    - Result: shows strong edge regardless of direction
 */
int magnitude(cv::Mat &sx, cv::Mat &sy, cv::Mat &dst)
{
    // Ensure both input images have the same size
    if (sx.size() != sy.size() || sx.type() != CV_16SC3 || sy.type() != CV_16SC3)
    {
        return -1;
    }

    // Create destination image as unsigned char
    dst.create(sx.size(), CV_8UC3);

    // Process each pixel
    for (int i = 0; i < sx.rows; i++)
    {
        cv::Vec3s *sxRow = sx.ptr<cv::Vec3s>(i);
        cv::Vec3s *syRow = sy.ptr<cv::Vec3s>(i);
        cv::Vec3b *dstRow = dst.ptr<cv::Vec3b>(i);

        for (int j = 0; j < sx.cols; j++)
        {
            // Compute magnitude for each channel
            for (int c = 0; c < 3; c++)
            {
                // Get gradient values
                short gx = sxRow[j][c];
                short gy = syRow[j][c];

                // Compute Euclidean magnitude: sqrt(gx² + gy²)
                float mag = sqrt(gx * gx + gy * gy);

                // Clamp to [0, 255] range and convert to unsigned char
                if (mag > 255)
                    mag = 255;

                dstRow[j][c] = (unsigned char)mag;
            }
        }
    }

    return 0;
}

/**
 * Blur and Quantize - blurs image then reduces to fixed color levels
 * @param src Source color image (cv::Mat)
 * @param dst Destination blurred and quantized image (cv::Mat)
 * @param levels Number of levels per color channel (default: 10)
 * @return 0 on success
 * Implementation details:
 * What it does:
    - First applies Gaussian blur to smooth the image
    - Then quantizes each color channel to specified number of levels
    - Quantization creates a posterized/cartoon effect
    - With levels=10, each channel has 10 values, giving 10³=1000 total colors

   Quantization algorithm:
    - Bucket size: b = 255 / levels
    - For each pixel value x:
      1. xt = x / b (integer division, finds which bucket)
      2. xf = xt * b (maps back to bucket representative value)

   Example with levels=10:
    - Bucket size b = 255/10 = 25
    - Input value x=137: xt=137/25=5, xf=5*25=125
    - Input value x=200: xt=200/25=8, xf=8*25=200
    - Result: smooth color bands instead of continuous gradients
 */
int blurQuantize(cv::Mat &src, cv::Mat &dst, int levels)
{
    // Step 1: Blur the image using our existing blur function
    cv::Mat blurred;
    blur5x5_2(src, blurred);

    // Step 2: Quantize the blurred image
    dst.create(blurred.size(), blurred.type());

    // Calculate bucket size
    int bucketSize = 255 / levels;

    // Process each pixel
    for (int i = 0; i < blurred.rows; i++)
    {
        cv::Vec3b *blurredRow = blurred.ptr<cv::Vec3b>(i);
        cv::Vec3b *dstRow = dst.ptr<cv::Vec3b>(i);

        for (int j = 0; j < blurred.cols; j++)
        {
            // Quantize each color channel
            for (int c = 0; c < 3; c++)
            {
                unsigned char x = blurredRow[j][c];

                // Find which bucket this value belongs to
                int xt = x / bucketSize;

                // Map back to the bucket's representative value
                unsigned char xf = xt * bucketSize;

                dstRow[j][c] = xf;
            }
        }
    }

    return 0;
}

/**
 * Negative Filter - inverts all color channels
 * @param src Source color image (cv::Mat)
 * @param dst Destination negative image (cv::Mat)
 * @return 0 on success
 *
 * Implementation details:
 * What it does:
 *  - For each pixel and each color channel:
 *      new_value = 255 - original_value
 *  - This inverts colors, producing a photographic negative effect
 *  - Operates independently on B, G, and R channels
 *  - Single-step pixel-wise operation (no neighborhood access)
 */
int negative(cv::Mat &src, cv::Mat &dst)
{
    // Create destination image with same size and type
    dst.create(src.size(), src.type());

    // Loop through each pixel
    for (int i = 0; i < src.rows; i++)
    {
        cv::Vec3b *srcRow = src.ptr<cv::Vec3b>(i);
        cv::Vec3b *dstRow = dst.ptr<cv::Vec3b>(i);

        for (int j = 0; j < src.cols; j++)
        {
            // Invert each color channel
            dstRow[j][0] = 255 - srcRow[j][0]; // Blue
            dstRow[j][1] = 255 - srcRow[j][1]; // Green
            dstRow[j][2] = 255 - srcRow[j][2]; // Red
        }
    }

    return 0;
}

/**
 * Face Blur-Quantize Filter
 * Applies blur+quantize to detected faces and greyscale to background
 * @param src Source color image
 * @param dst Output image
 * @param faces Vector of detected face rectangles
 * @param levels Quantization levels
 * @return 0 on success
 */
int faceBlurQuantize(
    cv::Mat &src,
    cv::Mat &dst,
    std::vector<cv::Rect> &faces,
    int levels)
{
    // Step 1: Create greyscale background
    cv::Mat greyBG;
    cv::cvtColor(src, greyBG, cv::COLOR_BGR2GRAY);
    cv::cvtColor(greyBG, greyBG, cv::COLOR_GRAY2BGR);

    // Step 2: Create blur-quantized version
    cv::Mat faceEffect;
    blurQuantize(src, faceEffect, levels);

    // Step 3: Composite result
    dst = greyBG.clone();

    for (const auto &face : faces)
    {
        // Safety check: ensure face rectangle is inside image
        cv::Rect safeFace = face & cv::Rect(0, 0, src.cols, src.rows);
        faceEffect(safeFace).copyTo(dst(safeFace));
    }

    return 0;
}

/**
 * Keep Red Filter
 * Keeps strong red pixels in color and converts everything else to greyscale.
 * @param src Source color image (cv::Mat)
 * @param dst Destination image (cv::Mat)
 * @return 0 on success
 *
 * Logic:
 * - If red channel is significantly stronger than green and blue,
 *   keep the original color pixel.
 * - Otherwise convert pixel to greyscale.
 */
int keepRed(cv::Mat &src, cv::Mat &dst)
{
    if (src.empty())
        return -1;

    dst.create(src.size(), src.type());

    for (int i = 0; i < src.rows; i++)
    {
        cv::Vec3b *srcRow = src.ptr<cv::Vec3b>(i);
        cv::Vec3b *dstRow = dst.ptr<cv::Vec3b>(i);

        for (int j = 0; j < src.cols; j++)
        {
            unsigned char b = srcRow[j][0];
            unsigned char g = srcRow[j][1];
            unsigned char r = srcRow[j][2];

            // Red dominance condition
            if (r > 120 && r > g + 20 && r > b + 20)
            {
                // Keep original color
                dstRow[j] = srcRow[j];
            }
            else
            {
                // Convert to greyscale
                unsigned char grey = (b + g + r) / 3;
                dstRow[j] = cv::Vec3b(grey, grey, grey);
            }
        }
    }

    return 0;
}