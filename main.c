

#include <stdio.h>
#include <string.h>
#include "error.c"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

int main(int argc, char *argv[])
{

    // check the input is valid file (.png and .jpg)
    int inp_count = argc;
    int width, height, channel;

    typedef struct {
        unsigned char r;
        unsigned char g;
        unsigned char b;
    } Color;

    Color palette[32] = {
    {0, 0, 0},
    {34, 32, 52},
    {69, 40, 60},
    {102, 57, 49},
    {143, 86, 59},
    {223, 113, 38},
    {217, 160, 102},
    {238, 195, 154},
    {251, 242, 54},
    {153, 229, 80},
    {106, 190, 48},
    {55, 148, 110},
    {75, 105, 47},
    {82, 75, 36},
    {50, 60, 57},
    {48, 96, 130},
    {91, 110, 225},
    {99, 155, 255},
    {95, 205, 228},
    {203, 219, 252},
    {255, 255, 255},
    {155, 173, 183},
    {132, 126, 135},
    {105, 106, 106},
    {89, 86, 82},
    {118, 66, 138},
    {172, 50, 50},
    {217, 87, 99},
    {215, 123, 186},
    {143, 151, 74},
    {194, 195, 199},
    {245, 230, 200}
};

    char *c1 = argv[1];
    if (inp_count != 2)
    {
        // check the data type of image
        char *extension = strrchr(c1, '.');

        if (extension == NULL)
        {
            printf("extension is not avalible ");
            return 1;
        }
        else if (strcmp(".png", extension) == 0)
        {
            unsigned char *pixel = stbi_load(argv[1], &width, &height, &channel, 0);

            int new_width = 128;
            int new_height = (height * new_width) / width;

            unsigned char *new_pixel = malloc(new_width * new_height * channel);

            for (int y = 0; y < new_height; y++)
            {

                for (int x = 0; x < new_width; x++)
                {

                    int original_x = x * width / new_width;
                    int original_y = y * height / new_height;

                    int original_index =
                        (original_y * width + original_x) * channel;

                    int new_index =
                        (y * new_width + x) * channel;

                    // Copy all channel of the pixel
                    for (int c = 0; c < channel; c++)
                    {
                        new_pixel[new_index + c] =
                            pixel[original_index + c];
                    }
                }
            }

            free(new_pixel);
            stbi_image_free(pixel);
        }
        else
        {
            // make general error
            general_error();
        }
    }

    printf("file not passed or to many input`s");

    return 0;
}