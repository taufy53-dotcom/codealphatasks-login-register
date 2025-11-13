#include <iostream>
#include <fstream>
#include <string>
#include <limits>
using namespace std;

// ---------- Function to check if username already exists ----------
bool usernameExists(const string& username) {
    ifstream file("users.txt");
    string storedUser, storedPass;

    while (file >> storedUser >> storedPass) {
        if (storedUser == username) {
            return true;
        }
    }
    return false;
}

// ---------- Registration Function ----------
void registerUser() {
    string username, password;

    cout << "\n--- User Registration ---\n";

    cout << "Enter username: ";
    cin >> username;

    // Validate username
    while (username.empty()) {
        cout << "❌ Username cannot be empty! Please enter again: ";
        cin >> username;
    }

    // Check if username already exists
    if (usernameExists(username)) {
        cout << "❌ Username already exists! Please choose another.\n";
        return;
    }

    // Take password input and validate until correct
    while (true) {
        cout << "Enter password (min 4 characters): ";
        cin >> password;

        if (password.length() < 4) {
            cout << "⚠️ Password too short! Please enter at least 4 characters.\n";
        } else {
            break;
        }
    }

    // Store credentials in file
    ofstream file("users.txt", ios::app); // append mode
    file << username << " " << password << endl;
    file.close();

    cout << "✅ Registration successful!\n";
}

// ---------- Login Function ----------
void loginUser() {
    string username, password;

    cout << "\n--- User Login ---\n";
    cout << "Enter username: ";
    cin >> username;

    ifstream file("users.txt");
    string storedUser, storedPass;
    bool userFound = false;

    while (file >> storedUser >> storedPass) {
        if (storedUser == username) {
            userFound = true;

            // Ask for password until correct
            while (true) {
                cout << "Enter password: ";
                cin >> password;

                if (password == storedPass) {
                    cout << "✅ Login successful! Welcome, " << username << "!\n";
                    return;
                } else {
                    cout << "❌ Incorrect password! Please try again.\n";
                }
            }
        }
    }

    file.close();

    if (!userFound)
        cout << "❌ Username not found! Please register first.\n";
}

// ---------- Main Function ----------
int main() {
    int choice;

    while (true) {
        cout << "\n========== LOGIN & REGISTRATION SYSTEM ==========\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "❌ Invalid input. Please enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                loginUser();
                break;
            case 3:
                cout << "👋 Exiting program. Goodbye!\n";
                return 0;
            default:
                cout << "❌ Invalid choice. Please try again.\n";
        }
    }

    return 0;
}

