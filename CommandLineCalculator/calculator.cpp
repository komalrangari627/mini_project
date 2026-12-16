
#include <iostream>
using namespace std;

int main() {

    int choice;
    double num1, num2;
    double result;

    while (true) {

        cout << "\nSelect operation:\n";
        cout << "1. Addition\n";
        cout << "2. Subtraction\n";
        cout << "3. Multiplication\n";
        cout << "4. Division\n";
        cout << "5. Exit\n";

        cout << "Enter your choice (1-5): ";
        cin >> choice;

        if (choice == 5) {
            cout << "Exiting the calculator. Thank you!" << endl;
            break;
        }

        if (choice < 1 || choice > 5) {
            cout << "Invalid choice! Try again." << endl;
            continue;
        }

        cout << "Enter the first number: ";
        cin >> num1;

        cout << "Enter the second number: ";
        cin >> num2;

        switch (choice) {

            case 1:
                result = num1 + num2;
                cout << "Result: " << result << endl;
                break;

            case 2:
                result = num1 - num2;
                cout << "Result: " << result << endl;
                break;

            case 3:
                result = num1 * num2;
                cout << "Result: " << result << endl;
                break;

            case 4:
                if (num2 == 0) {
                    cout << "Error: Division by zero is not allowed." << endl;
                }
                else {
                    result = num1 / num2;
                    cout << "Result: " << result << endl;
                }
                break;

            default:
                cout << "Invalid operation!" << endl;
        }
    }

    return 0;
}
