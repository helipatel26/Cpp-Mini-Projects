
/*
 * MINI-PROJECT 1: HIGHER OR LOWER GAME
 *
 * Description:
 * The computer randomly generates a number between 1 and 100.
 * The user tries to guess the number.
 * After each attempt, the program indicates whether the guess
 * is too small or too big.
 * The game ends when the correct number is found.
 */

#include <iostream>  // For cout and cin
#include <cstdlib>   // For rand() and srand()
#include <ctime>     // For time()

using namespace std;

int main() {

    // 1. Initialize random number generation
    // This ensures a different random sequence each time
    srand(time(0));

    // 2. Generate a random number between 1 and 100
    int secret = rand() % 100 + 1;

    // 3. Declare variables
    int guess;
    int attempts = 0;

    // 4. Display game instructions
    cout << "=== HIGHER OR LOWER GAME ===" << endl;
    cout << "Find the number between 1 and 100!" << endl;

    // 5. Repeat until the user finds the correct number
    do {

        cout << "\nYour try: ";

        // Read the user's guess
        cin >> guess;

        // Check for invalid input
        if (cin.fail()) {

            cout << "Invalid input! Please enter a number." << endl;

            cin.clear();
            cin.ignore(10000, '\n');

            continue;
        }

        // Check whether the number is within the valid range
        if (guess < 1 || guess > 100) {

            cout << "Please enter a number between 1 and 100." << endl;

            continue;
        }

        // Count valid attempts
        attempts++;

        // 6. Compare the guess with the secret number
        if (guess < secret) {

            cout << "Too small! Try a higher number." << endl;

        }
        else if (guess > secret) {

            cout << "Too big! Try a lower number." << endl;

        }
        else {

            cout << "\nCongratulations! You found it!" << endl;
            cout << "The secret number was: " << secret << endl;
            cout << "Number of attempts: " << attempts << endl;

        }

    } while (guess != secret);

    // 7. End the game
    cout << "\nThanks for playing!" << endl;

    return 0;
}
