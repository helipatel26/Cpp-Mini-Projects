
/*
 * MINI-PROJECT 3: ROCK PAPER SCISSORS
 *
 * Description:
 * A console-based Rock Paper Scissors game.
 * The player chooses Rock, Paper, or Scissors.
 * The computer randomly selects its move.
 * The program compares both moves and determines
 * whether the player wins, loses, or draws.
 */

#include <iostream>  // For input and output
#include <cstdlib>   // For rand() and srand()
#include <ctime>     // For time()
#include <cctype>    // For tolower()

using namespace std;

// FUNCTION 1: Generate the computer's move
char getComputerMove() {

    // Generate a random number between 0 and 2
    int move = rand() % 3;

    // Return the corresponding computer move
    if (move == 0) {
        return 'p';  // Paper
    }
    else if (move == 1) {
        return 's';  // Scissors
    }

    return 'r';      // Rock
}

// FUNCTION 2: Determine the game result
// Returns 1 for player win, 0 for draw, -1 for loss
int getResults(char playerMove, char computerMove) {

    // Check for a draw
    if (playerMove == computerMove) {
        return 0;
    }

    // Player wins
    if (playerMove == 's' && computerMove == 'p') {
        return 1;
    }

    if (playerMove == 'p' && computerMove == 'r') {
        return 1;
    }

    if (playerMove == 'r' && computerMove == 's') {
        return 1;
    }

    // All remaining valid combinations are losses
    return -1;
}

// FUNCTION 3: Main function
int main() {

    // Initialize random number generation once
    srand(time(0));

    char playerMove;
    char computerMove;
    int result;

    // Display the game title and instructions
    cout << "==================================" << endl;
    cout << "       ROCK PAPER SCISSORS        " << endl;
    cout << "==================================" << endl;

    cout << "\nChoose your move:" << endl;
    cout << "r = Rock" << endl;
    cout << "p = Paper" << endl;
    cout << "s = Scissors" << endl;

    // Ask the player for a valid move
    while (true) {

        cout << "\nEnter your choice: ";
        cin >> playerMove;

        // Convert uppercase input to lowercase
        playerMove = tolower(
            static_cast<unsigned char>(playerMove)
        );

        // Validate the player's choice
        if (playerMove == 'r' ||
            playerMove == 'p' ||
            playerMove == 's') {

            break;
        }
        else {
            cout << "Invalid choice! Please enter r, p, or s."
                 << endl;
        }
    }

    // Generate the computer's move
    computerMove = getComputerMove();

    // Determine the result
    result = getResults(playerMove, computerMove);

    // Display both moves
    cout << "\nYour move: " << playerMove << endl;
    cout << "Computer's move: " << computerMove << endl;

    // Display the winner
    if (result == 1) {

        cout << "\nCongratulations! You won!" << endl;

    }
    else if (result == 0) {

        cout << "\nIt's a draw!" << endl;

    }
    else {

        cout << "\nComputer won! Better luck next time!" << endl;

    }

    cout << "\nThanks for playing!" << endl;

    return 0;
}
