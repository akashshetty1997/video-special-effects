CS 5330 Project 1: Video Special Effects


TEAM MEMBERS:
- Akash Shridhar Shetty
- Skandhan Madhusudhana

VIDEOS:
None

TIME TRAVEL DAYS:
Not using any time travel days for this project.

FILES SUBMITTED:
- imgDisplay.cpp
- vidDisplay.cpp
- filter.cpp
- filter.h
- faceDetect.cpp
- faceDetect.h
- DA2Network.hpp
- Makefile
- readme.txt
- report.pdf

ADDITIONAL NOTES:
- ONNX Runtime version: Used 1.17.1 (manually downloaded) instead of Homebrew 1.23.2 due to model compatibility issues with the provided model_fp16.onnx file
- Face detection uses haarcascade_frontalface_alt2.xml (provided by professor)
- Depth estimation uses model_fp16.onnx with Depth Anything V2 network
- All filters run in real-time on video stream at interactive frame rates

COMPILATION NOTES:
The project requires ONNX Runtime 1.17.1 which is included locally in the onnxruntime-osx-arm64-1.17.1/ directory due to version incompatibility between the provided model and Homebrew's ONNX Runtime 1.23.2. The Makefile is configured to use this local version with appropriate rpath settings.

To compile:
  make clean
  make

To run:
  ./bin/vidDisplay


FILTER DISTRIBUTION BY TEAM MEMBER


AKASH SHRIDHAR SHETTY (7 filters):
Easy Filters:
  'g' - OpenCV Greyscale: Uses cv::cvtColor for standard luminance-weighted conversion
  'h' - Custom Greyscale: Averages RGB channels (B+G+R)/3 for each pixel
  'p' - Sepia Tone: Matrix transformation with weighted RGB coefficients for vintage effect
  'k' - Negative: Pixel-wise inversion (255-value) for each RGB channel
  'b' - 5x5 Gaussian Blur: Optimized separable filter implementation [1 2 4 2 1]
  'x' - Sobel X: 3x3 separable filter for vertical edge detection (positive right)
  'y' - Sobel Y: 3x3 separable filter for horizontal edge detection (positive up)


SKANDHAN MADHUSUDHANA (7 filters):
Easy Filters:
  'n' - Normal Mode: Pass-through display of original video frame
  'f' - Face Detection: Haar Cascade-based face detection with bounding boxes
  'e' - Keep Red: Preserves red-dominant pixels in color, converts rest to greyscale
  'l' - Blur Quantize: Combines blur with color quantization for cartoon effect
  'm' - Gradient Magnitude: Euclidean combination of Sobel X and Y: sqrt(sx² + sy²)
  'd' - Depth Visualization: Depth Anything V2 network with INFERNO colormap
  'r' - Depth-Based Focus: Blurs background based on depth, keeps foreground sharp
  'c' - Face Blur-Quantize: Applies blur+quantize to faces, greyscale to background



CONTROLS SUMMARY

  'n' - Normal color mode
  'g' - OpenCV greyscale
  'h' - Custom greyscale
  'p' - Sepia tone
  'b' - Gaussian blur (5x5)
  'x' - Sobel X (vertical edges)
  'y' - Sobel Y (horizontal edges)
  'm' - Gradient magnitude
  'l' - Blur quantize (cartoon effect)
  'd' - Depth visualization
  'r' - Depth-based focus effect
  'f' - Toggle face detection overlay
  'k' - Negative (color inversion)
  'e' - Red color isolation
  'c' - Face blur-quantize with grey background
  's' - Save screenshot
  'q' - Quit



THREE ADDITIONAL EFFECTS (Task 12 - "Implement three more effects")

1. 'k' - Negative/Color Inversion (Akash)
   - Type: Single-step pixel-wise modification
   - Implementation: Inverts each RGB channel using formula: new_value = 255 - original_value

2. 'e' - Red Color Isolation (Skandhan)
   - Type: Single-step pixel-wise modification
   - Implementation: Analyzes RGB values; if red > 120 and red dominates other channels,
     keeps original color; otherwise converts to greyscale

3. 'c' - Face Blur-Quantize with Greyscale Background (Skandhan)
   - Type: Area-based computation + Face detection integration
   - Implementation: Detects faces using Haar Cascade, applies Gaussian blur + color
     quantization to face regions, converts background to greyscale


TASK 12 REQUIREMENTS SATISFIED:
✓ Pixel-wise modification: 'k' (negative) and 'e' (red isolation)
✓ Area-based computation: 'c' (face blur-quantize uses Gaussian blur)
✓ Face detection integration: 'c' (face blur-quantize uses Haar Cascade)



DEPTH-BASED CREATIVE FILTER (Task 11 - "Use Depth Anything V2")

'r' - Depth-Based Focus Effect (Skandhan)
   - Uses Depth Anything V2 network to estimate per-pixel depth
   - Creates heavily blurred version of frame (35x35 Gaussian)
   - Enhances depth contrast using power transform for sharper transitions
   - Blends sharp foreground with blurred background based on depth values
   - Result: Simulates shallow depth-of-field / portrait mode effect