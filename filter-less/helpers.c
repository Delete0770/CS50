#include "helpers.h"
#include <math.h>

#include <stdio.h>
#include <stdlib.h>

#define RED_COLOUR 0
#define GREEN_COLOUR 1
#define BLUE_COLOUR 2

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    int n;
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            n = image[i][j].rgbtRed;
            n += image[i][j].rgbtGreen;
            n += image[i][j].rgbtBlue;
            n /= 3;

            if (n > 255)
            {
                n = 255;
            }

            n = (int) round(n);
            image[i][j].rgbtRed = n;
            image[i][j].rgbtGreen = n;
            image[i][j].rgbtBlue = n;
        }
    }
    return;
}

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    float sepiaRed;
    float sepiaGreen;
    float sepiaBlue;

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            sepiaRed = 0.393 * image[i][j].rgbtRed + 0.769 * image[i][j].rgbtGreen + 0.189 * image[i][j].rgbtBlue;
            sepiaGreen = 0.349 * image[i][j].rgbtRed + 0.686 * image[i][j].rgbtGreen + 0.168 * image[i][j].rgbtBlue;
            sepiaBlue = 0.272 * image[i][j].rgbtRed + 0.534 * image[i][j].rgbtGreen + 0.131 * image[i][j].rgbtBlue;

            if (sepiaRed > 255)
            {
                sepiaRed = 255;
            }
            if (sepiaGreen > 255)
            {
                sepiaGreen = 255;
            }
            if (sepiaBlue > 255)
            {
                sepiaBlue = 255;
            }

            image[i][j].rgbtRed = (int) round(sepiaRed);
            image[i][j].rgbtGreen = (int) round(sepiaGreen);
            image[i][j].rgbtBlue = (int) round(sepiaBlue);
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE temp;
    int half = floor(width / 2);
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < half; j++)
        {
            temp = image[i][j];
            image[i][j] = image[i][width - j - 1];
            image[i][width - j - 1] = temp;
        }
    }
    return;
}

// getBlur
int getBlur(int i, int j, int height, int width, RGBTRIPLE any_image[height][width], int colour_position)
{
    int counter = 0;
    int sum = 0;
    for (int row = i - 1; row <= (i + 1); row++)
    {
        for (int column = j - 1; column <= (j + 1); column++)
        {
            if (row < 0 || row >= height || column < 0 || column >= width)
            {
                continue;
            }
            if (colour_position == RED_COLOUR)
            {
                sum += any_image[row][column].rgbtRed;
            }
            else if (colour_position == GREEN_COLOUR)
            {
                sum += any_image[row][column].rgbtGreen;
            }
            else
            {
                sum += any_image[row][column].rgbtBlue;
            }
            counter++;
        }
    }
    return round(sum / counter);
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE copy_image[height][width];
    RGBTRIPLE new_image[height][width];

    // Copy the image to a copy image
    for (int row = 0; row < height; row++)
    {
        for (int column = 0; column < width; column++)
        {
            copy_image[row][column] = image[row][column];
        }
    }

    // Change the values of the origanal image using the copy
    for (int row = 0; row < height; row++)
    {
        for (int column = 0; column < width; column++)
        {
            image[row][column].rgbtRed = getBlur(row, column, height, width, copy_image, 0);
            image[row][column].rgbtGreen = getBlur(row, column, height, width, copy_image, 1);
            image[row][column].rgbtBlue = getBlur(row, column, height, width, copy_image, 2);
        }
    }
    return;
}
