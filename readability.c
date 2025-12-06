#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

// declaring functions
float calc_avg_per_100(int A, int B);
int calculate_reading_index(float L, float S);
void display_grade(int index);

int main(void)
{
    // get user text input
    string sentence = get_string("Text: ");

    // initialize variables for control of letter, sentence and word count
    int space_count = 0;
    int letter_count = 0;
    int sentence_count = 0;

    // initialize variables for marks that signify end of sentence
    int dot = 46;
    int exclamation_p = 33;
    int question_mark = 63;

    // loop through each character of text input
    for (int i = 0, length = strlen(sentence); i < length; i++)
    {
        // check if character is a space mark based on ASCII code
        if (sentence[i] == 32)
        {
            // increase space count
            space_count++;
        }

        // check is character is a letter
        else if (isalpha(sentence[i]))
        {
            // increase letter count
            letter_count++;
        }

        // check if character is a dot, exclamation point or question mark based in ASCII code
        else if (sentence[i] == dot || sentence[i] == exclamation_p || sentence[i] == question_mark)
        {
            // increase sentence count
            sentence_count++;
        }
    }

    // word count is one greater than space count, assuming we are dealing with normally inputted
    // sentences(no spaces before and after sentence, etc.)
    int word_count = space_count + 1;

    // get average number of letters and sentences per 100 words
    float average_letters = calc_avg_per_100(letter_count, word_count);
    float average_sentence = calc_avg_per_100(sentence_count, word_count);

    // get index(grade) of text inputted by user
    int index = calculate_reading_index(average_letters, average_sentence);

    // display grade to user
    display_grade(index);
}
// function for calculating average number of units of A per 100 units of B
float calc_avg_per_100(int A, int B)
{
    // get how much number B is off from 100
    float multiplier = 100 / (float) B;

    // multiply A by multiplier
    float average_a = (float) A * multiplier;

    // return number A
    return average_a;
}

// function for calculating grade level of text based on L(average number of letters per 100 words)
// and S(average number of sentences per 100 words)
int calculate_reading_index(float L, float S)
{
    // Coleman-Liau index formula for calculating level of reading based on US grade system
    int index = round(0.0588 * L - 0.296 * S - 15.8);

    // return index
    return index;
}

// funtion for displaying grade to user
void display_grade(int index)
{
    // display corresponding grade based in index value
    if (index < 1)
    {
        printf("Before Grade 1\n");
    }
    else if (index >= 16)
    {
        printf("Grade 16+\n");
    }
    else
    {
        printf("Grade %i\n", index);
    }
}
