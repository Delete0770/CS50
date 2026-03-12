#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 512
#define ELEM_SIZE sizeof(BYTE)

typedef uint8_t BYTE;

FILE *new_file;
BYTE buffer[BLOCK_SIZE];

//int n;
int check;
int n;
int i;

char filename[8];
bool writing = false;

void preheader();
void createnew();

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: recover FILE_NAME\n");
        return 1;
    }

    FILE *file = fopen(argv[1], "r");

    if (file != NULL)
    {
        n = 0;
        i = 0;
        check = 0;
        // = malloc(BLOCK_SIZE);
        while (fread(buffer, ELEM_SIZE, BLOCK_SIZE, file) == BLOCK_SIZE)
        {
            //printf("At least we're in the while loop\n");

            //printf("Memory allocated\n");

            //if (buffer == NULL)
            //{
                //return 1;
            //}
            // https://stackoverflow.com/questions/62605698/cs50-pset4-recover-why-does-writing-entire-file-to-memory-fail-check50
            // https://stackoverflow.com/questions/73213045/how-to-cast-convert-an-unsigned-char-array-to-a-const-unsigned-char-array-in-c

            if (buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff && (buffer[3] & 0xf0) == 0xe0)
            {
                printf("We found the start of an JPEG\n");

                // if any old file close that file
                preheader();
                n++;

                // write this block to the current file
                fwrite(buffer, ELEM_SIZE, BLOCK_SIZE, new_file);
            }
            else
            {
                if (writing == true)
                {
                    // write this block to the current file
                    printf("Write new blog\n");
                    fwrite(buffer, ELEM_SIZE, BLOCK_SIZE, new_file);
                }
                else
                {
                    printf("Random block\n");
                }
            }
            printf("At least it's reading %i block(s)\n\n", i+1);
            i++;
        }
        //free(buffer);
        fclose(new_file);
        fclose(file);
    }
}

void preheader()
{
    if (writing == true)
    {
        printf("writing == true\n");
        fclose(new_file);
    }
    createnew();
    //*n++;
    writing = true;
}

void createnew()
{
    // create new file and open new file to write to
    sprintf(filename, "%03i.jpg", n);
    new_file = fopen(filename, "w");
    printf("Opened a new file named: %s\n", filename);
}