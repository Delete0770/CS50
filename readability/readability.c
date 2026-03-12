#include <cs50.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

int letters;    // count letters
int sentences;  // count centences
int words = 1;  // count words

int main(void)
{
    // index = 0.0588 * L - 0.296 * S - 15 / average num of letters per 100
    string text = get_string("Text: "); // prompt the user for a string of text using get_string

    for (int i = 0, n = strlen(text); i < n; i++)
    {

        if (isupper(text[i]) || islower(text[i]))
        {
            letters++;
        }
        else if (text[i] == 32)
        {
            words++;
        }
        else if (text[i] == 33 || text[i] == 46 || text[i] == 63) //
        {
            sentences++;
        }
        else
        {
            // nothing else
        }
    }

    float L = letters / (float) words * 100;
    float S = sentences / (float) words * 100;
    float index = 0.0588 * L - 0.296 * S - 15.8;

    if (index <= 1)
    {
        printf("Before Grade 1"); // if under 1 "Before Grade 1"
    }

    else if (index >= 16)
    {
        printf("Grade: 16+"); // if 16 or higher print 16+
    }

    else
    {
        printf("Grade: %i\n", (int) round(index)); // output "Grade X" where X is the grade level
    }
}
