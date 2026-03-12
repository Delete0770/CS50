#include <cs50.h>
#include <stdio.h>
#include <string.h>

// Max number of candidates
#define MAX 9

// Candidates have name and vote count
typedef struct
{
    string name;
    int votes;
}
candidate;

// Array of candidates
candidate candidates[MAX];

// Number of candidates
int candidate_count;

// Function prototypes
bool vote(string name);
void print_winner(void);

int main(int argc, string argv[])
{
    // Check for invalid usage
    if (argc < 2)
    {
        printf("Usage: plurality [candidate ...]\n");
        return 1;
    }

    // Populate array of candidates
    candidate_count = argc - 1;
    if (candidate_count > MAX)
    {
        printf("Maximum number of candidates is %i\n", MAX);
        return 2;
    }
    for (int i = 0; i < candidate_count; i++)
    {
        candidates[i].name = argv[i + 1];
        candidates[i].votes = 0;
    }

    int voter_count = get_int("Number of voters: ");

    // Loop over all voters
    for (int i = 0; i < voter_count; i++)
    {
        string name = get_string("Vote: ");

        // Check for invalid vote
        if (!vote(name))
        {
            printf("Invalid vote.\n");
        }
    }

    // Display winner of election
    print_winner();
}

// Update vote totals given a new vote
bool vote(string name)
{
    int j = candidate_count;
    // Loops throught all of candidates. If the candidate exists, they get a vote and it returns true. j counts how many candidates we've looped trought.
    for (int i = 0; i < candidate_count; i++)
    {
        if (strcmp(candidates[i].name, name) == 0)
        {
            candidates[i].votes++;
            j --;
            return true;
        }
    }
    // If the candidate doesn't exists it returns false. By checking if j == 0.
    if (j == 0)
    {
        return false;
    }
    return 0;
}

// Print the winner (or winners) of the election
void print_winner(void)
{
    int x = 0;
    int y;
    int tie;

    // Loops throught all the candidates. Checks for the highest number of votes, stores this and sets tie to 0. If another vote is equal it sets adds 1 to tie.
    // Only the first position of the highest value is stored.
    for (int i = 0; i < candidate_count; i++)
    {
        if (candidates[i].votes == x)
        {
            tie ++;
        }
        else if (candidates[i].votes > x)
        {
            tie = 0;
            x = candidates[i].votes;
            y = i;
        }
    }
    // If there is a tie between 1 or more
    if (tie > 0)
    {
        // Since the position of the first highest value is stored, we only have to iterate from there.
        // Since we know how many we ties there are, we don't have to iterate more than that.
        for (int i = y; i < candidate_count; i++)
        {
            if (candidates[i].votes == x)
            {
                printf("%s\n", candidates[i].name);
            }
        }
    }
    // If there is no tie, just print the highest.
    else
    {
        printf("%s\n", candidates[y].name);
    }
}