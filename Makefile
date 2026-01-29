# Compiler settings
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Iinclude

# OpenCV Configuration
OPENCV_CFLAGS = $(shell pkg-config --cflags opencv4)
OPENCV_LIBS = $(shell pkg-config --libs opencv4)

# ONNX Runtime Configuration (Local downloaded version 1.17.1)
ONNX_INCLUDE = -Ionnxruntime-osx-arm64-1.17.1/include
ONNX_LIBS = -Lonnxruntime-osx-arm64-1.17.1/lib -lonnxruntime
ONNX_RPATH = -Wl,-rpath,$(shell pwd)/onnxruntime-osx-arm64-1.17.1/lib

# Combine flags
CXXFLAGS += $(OPENCV_CFLAGS) $(ONNX_INCLUDE)
LDFLAGS = $(OPENCV_LIBS) $(ONNX_LIBS) $(ONNX_RPATH)

# Directories
SRC_DIR = src
BUILD_DIR = build
BIN_DIR = bin
INCLUDE_DIR = include
TIMEBLUR_DIR = timeBlur

# Create build directory if it doesn't exist
$(shell mkdir -p $(BUILD_DIR))
$(shell mkdir -p $(BIN_DIR))

# --- TARGETS ---

# Default target: builds all programs
all: $(BIN_DIR)/imgDisplay $(BIN_DIR)/vidDisplay $(BIN_DIR)/timeBlur

# Task 1: Image Display (single file, no object files needed)
$(BIN_DIR)/imgDisplay: $(SRC_DIR)/imgDisplay.cpp
	$(CXX) $(CXXFLAGS) $< -o $@ $(OPENCV_LIBS)

# Task 2-5: Video Display (links multiple object files including face detection)
$(BIN_DIR)/vidDisplay: $(BUILD_DIR)/vidDisplay.o $(BUILD_DIR)/filter.o $(BUILD_DIR)/faceDetect.o
	$(CXX) $^ -o $@ $(LDFLAGS)

# Task 6: Blur Timing Program (from timeBlur directory)
$(BIN_DIR)/timeBlur: $(TIMEBLUR_DIR)/timeBlur.cpp $(BUILD_DIR)/filter.o
	$(CXX) $(CXXFLAGS) $^ -o $@ $(OPENCV_LIBS)

# Compile .cpp files in src/ to .o files in build/
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean everything
clean:
	rm -f $(BUILD_DIR)/*.o $(BIN_DIR)/*

# For debugging: show what make is doing
debug:
	@echo "Sources: $(wildcard $(SRC_DIR)/*.cpp)"
	@echo "TimeBlur: $(TIMEBLUR_DIR)/timeBlur.cpp"
	@echo "CXXFLAGS: $(CXXFLAGS)"
	@echo "LDFLAGS: $(LDFLAGS)"