#include <iostream>
#include <vector>
#include <string>


// Define the RGB pixel structure
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"


#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

using namespace std;

struct RGB {
    unsigned char r, g, b;
};

//threshold = brightness level that decides black vs white
vector<vector<unsigned char>> singleTresholdColor(const vector<vector<RGB>>& colorImage,int threshold=128)
{
    int height=colorImage.size();
    int width=colorImage[0].size();
    //Get image dimensions
    //Create output image (2D grid of bytes for black/white)
    vector<vector<unsigned char>>binaryImage(height, std::vector<unsigned char>(width));

        for (int y = 0; y < height; y++) 
        
    {
            for (int x = 0; x < width; x++) 
            {
                    // Calculate brightness from RGB directly
                    //(R + G + B) / 3 = overall brightness of the pixel
                    int brightness = 
                    (colorImage[y][x].r + colorImage[y][x].g + colorImage[y][x].b) / 3;
                 if (brightness >= threshold) {
                        binaryImage[y][x] = 255; // WHITE
                    } else {
                        binaryImage[y][x] = 0;   // BLACK
                    }
            }
        //If brightness ≥ threshold → make pixel WHITE (255)
        //If brightness < threshold → make pixel BLACK (0)


    }

    std::cout << "Single color threshold applied! Threshold: " << threshold << std::endl;

    return binaryImage;
}




/*

lowThreshold = below this → BLACK

highThreshold = above this → WHITE

Between them → GRAY

*/


vector<vector<unsigned char>> doubleThreshold(const vector<vector<RGB>> & colorImage,int lowThreshold = 85, int highThreshold = 170) {

        int height=colorImage.size();
        int width=colorImage[0].size();

        vector<vector<unsigned char>> ternaryImage
        (height, std::vector<unsigned char>(width));

        for (int y = 0; y < height; y++) 
        {
            for (int x = 0; x < width; x++) 
            {

                // Calculate brightness from RGB directly
                //Three zones:
                //Dark pixels (0-84) → BLACK (0)
                //Medium pixels (85-169) → GRAY (128)
                //Bright pixels (170-255) → WHITE (255)

                int brightness = (colorImage[y][x].r + colorImage[y][x].g + colorImage[y][x].b) / 3;
                if (brightness < lowThreshold) {
                    ternaryImage[y][x] = 0;        // BLACK
                } else if (brightness >= highThreshold) {
                    ternaryImage[y][x] = 255;      // WHITE
                } else {
                    ternaryImage[y][x] = 128;      // GRAY (middle zone)
                }
            }
        }
    cout << "Double color threshold applied! Low: " << lowThreshold << ", High: " << highThreshold << std::endl;
    return ternaryImage;
}


// Function to save color images (RGB)
void saveColorImage(const std::string& filename, const std::vector<std::vector<RGB>>& colorImage) 
{
    int height = colorImage.size();
    int width = colorImage[0].size();
    
    // Convert 2D vector to 1D array for stb_image_write
    std::vector<unsigned char> imageData(width * height * 3);
    
    for (int y = 0; y < height; y++) 
    {
        for (int x = 0; x < width; x++) 
        {
            int index = (y * width + x) * 3;
            imageData[index] = colorImage[y][x].r;     // Red
            imageData[index + 1] = colorImage[y][x].g; // Green
            imageData[index + 2] = colorImage[y][x].b; // Blue
        }
    }

    // Save as PNG (3 channels for RGB)
    if (stbi_write_png(filename.c_str(), width, height, 3, imageData.data(), width * 3)) {
        std::cout << "Saved: " << filename << std::endl;
    } else {
        std::cout << "Failed to save: " << filename << std::endl;
    }
}


// Function to save black & white images (1 channel)
void saveBinaryImage(const std::string& filename, const std::vector<std::vector<unsigned char>>& binaryImage) {
    int height = binaryImage.size();
    int width = binaryImage[0].size();
    
    // Convert 2D vector to 1D array for stb_image_write
    std::vector<unsigned char> imageData(width * height);
    
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            imageData[y * width + x] = binaryImage[y][x];
        }
    }

    // Save as PNG (1 channel for black & white)
    if (stbi_write_png(filename.c_str(), width, height, 1, imageData.data(), width)) {
        std::cout << "Saved: " << filename << std::endl;
    } else {
        std::cout << "Failed to save: " << filename << std::endl;
    }
}








//vecto is a dynamic array like LIFO

std::vector<std::vector<RGB>>loadImage(const std::string& filename, int& width,int& height)
     {

         // Create an empty image container
        vector<vector<RGB>> image;
        
        int chanels;
        unsigned char* data = stbi_load(filename.c_str(), &width, &height, &chanels, 3);
                /*stbi_load.
                It contains all pixels in one long array like:
                R G B R G B R G B ...*/

                // Check if loading worked
    if (data == nullptr) 
    {
        std::cout << "Error loading image: " << stbi_failure_reason() << std::endl;
        return image; // Return empty image
    }



    // Step 4: Prepare our 2D grid to store pixels
    // Make it the same size as the image: height rows, width columns
    image.resize(height,vector<RGB>(width));

    // Step 5: Copy pixel data to our organized structure
    for (int y = 0; y < height; y++) 
    {

        for (int x = 0; x < width; x++) 
        {
            // Calculate position in the flat data array
            int index = (y * width + x) * 3;
            
            // Copy RGB values to our organized structure
            image[y][x].r = data[index];     // Red
            image[y][x].g = data[index + 1]; // Green
            image[y][x].b = data[index + 2]; // Blue
        }
    }


     // Step 6: Clean up the raw data
    stbi_image_free(data);
    
    std::cout << "Image loaded successfully!" << std::endl;
    std::cout << "Dimensions: " << width << " x " << height << std::endl;
    std::cout << "Channels: 3 (RGB)" << std::endl;
    
    return image;
    





}




 void printImageInfo(const std::vector<std::vector<RGB>>& image, int width, int height) {
    std::cout << "\n=== Image Details ===" << std::endl;
    std::cout << "Width: " << width << " pixels" << std::endl;
    std::cout << "Height: " << height << " pixels" << std::endl;
    std::cout << "Total pixels: " << width * height << std::endl;
    
    if (!image.empty()) {
        std::cout << "\nFirst few pixels (RGB values):" << std::endl;
        // Show first 3 pixels of first 2 rows
        for (int y = 0; y < 2 && y < height; y++) {
            std::cout << "Row " << y << ": ";
            for (int x = 0; x < 3 && x < width; x++) {
                std::cout << "(" << (int)image[y][x].r << "," 
                          << (int)image[y][x].g << "," 
                          << (int)image[y][x].b << ") ";
            }
            std::cout << std::endl;
        }
    }
}


int main() {
    string filename = "dog.jpg";
    int width, height;

    cout << "Loading " << filename << "..." << endl;
    auto image = loadImage(filename, width, height);

    if (!image.empty()) {
        printImageInfo(image, width, height);
        
        // Apply thresholds directly on color image
        cout << "\nStep 1: Applying single threshold directly on color..." << endl;
        auto singleThresh = singleTresholdColor(image, 128);
        
        cout << "\nStep 2: Applying double threshold directly on color..." << endl;
        auto doubleThresh = doubleThreshold(image, 85, 170);
        
        // Save results
        cout << "\nStep 3: Saving results..." << endl;
        saveColorImage("original.png", image);
        saveBinaryImage("single_threshold_color.png", singleThresh);
        saveBinaryImage("double_threshold_color.png", doubleThresh);
        
        cout << "\n=== PROCESSING COMPLETE ===" << endl;
        cout << "Working DIRECTLY with color image - no grayscale conversion!" << endl;
        cout << "Generated files:" << endl;
        cout << "- original.png (color)" << endl;
        cout << "- single_threshold_color.png (pure black & white from color)" << endl;
        cout << "- double_threshold_color.png (black, gray, white from color)" << endl;
        
    } else {
        std::cout << "Failed to load " << filename << std::endl;
    }

    return 0;
}
