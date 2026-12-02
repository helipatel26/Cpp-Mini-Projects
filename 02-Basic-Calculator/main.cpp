
/*
 * MINI-PROJECT 2: BASIC CALCULATOR
 *
 * Description:
 * A simple calculator that performs four basic arithmetic
 * operations: addition, subtraction, multiplication and division.
 *
 * The user enters an operator and two numbers.
 * The program calculates and displays the result.
 * It also handles invalid operators and division by zero.
 */

#include <iostream>

using namespace std;

int main() {

    // 1. Declare variables
    char op;                  // Stores the arithmetic operator
    double a, b, res = 0;      // Stores the two numbers and result
    bool Err = false;          // Flag to detect errors

    // 2. Ask the user to enter an operator
    cout << "=== BASIC CALCULATOR ===" << endl;

    cout << "Enter an operator (+, -, *, /): ";
    cin >> op;

    // 3. Ask the user to enter two numbers
    cout << "Enter two numbers: ";
    cin >> a >> b;

    // 4. Perform the selected arithmetic operation
    switch (op) {

        case '+':
            res = a + b;
            break;

        case '-':
            res = a - b;
            break;

        case '*':
            res = a * b;
            break;

        case '/':

            // Check whether the second number is zero
            if (b != 0) {
                res = a / b;
            }
            else {
                cout << "Error! Division by zero is not allowed."
                     << endl;

                Err = true;
            }

            break;

        // Handle an invalid operator
        default:
            cout << "Error! Invalid operator." << endl;
            Err = true;
    }

    // 5. Display the result only if there is no error
    if (!Err) {
        cout << "Result: " << res << endl;
    }

    return 0;
}
