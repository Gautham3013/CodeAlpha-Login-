#include <iostream>
#include <fstream>
#include <string>
using namespace std;

void registerUser() {
    string username, password;
    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;

    if (username.empty() || password.empty()) {
        cout << "Username and password cannot be empty.\n";
        return;
    }

    ifstream readFile("users.txt");
    string fileUser, filePass;

    while (readFile >> fileUser >> filePass) {
        if (fileUser == username) {
            cout << "Username already exists. Try another.\n";
            readFile.close();
            return;
        }
    }
    readFile.close();

    ofstream writeFile("users.txt", ios::app);
    writeFile << username << " " << password << endl;
    writeFile.close();

    cout << "Registration successful!\n";
}

void loginUser() {
    string username, password;
    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;

    ifstream readFile("users.txt");
    string fileUser, filePass;
    bool found = false;

    while (readFile >> fileUser >> filePass) {
        if (fileUser == username && filePass == password) {
            found = true;
            break;
        }
    }
    readFile.close();

    if (found)
        cout << "Login successful!\n";
    else
        cout << "Invalid username or password.\n";
}

int main() {
    int choice;

    do {
        cout << "\n1. Register\n2. Login\n3. Exit\nEnter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                loginUser();
                break;
            case 3:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (choice != 3);

    return 0;
}