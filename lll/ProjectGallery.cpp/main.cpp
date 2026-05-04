#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

// The Secret Key to unlock the program (Give this to users after they pay)
const string VIP_KEY = "HANEEN-100-PRO"; 

// Your private payment number
const string MY_PRIVATE_NUMBER = "01017246851"; 

struct Project {
    string ownerName;
    string projectName;
    string description;
};

// Check if the user has already activated the program
bool isPaidMember() {
    ifstream file("membership.dat");
    string status;
    if (file >> status) return (status == "PAID");
    return false;
}

// Function to handle payment and activation
void showPaymentDetails() {
    char confirm;
    cout << "\n[!] RESTRICTED AREA: Premium Members Only." << endl;
    cout << "To upload or browse projects, you must pay 100 EGP." << endl;
    cout << "Would you like to see payment details? (y/n): ";
    cin >> confirm;

    if (confirm == 'y' || confirm == 'Y') {
        cout << "\n===========================================" << endl;
        cout << "             PAYMENT INFORMATION           " << endl;
        cout << "===========================================" << endl;
        cout << "1. Send 100 EGP via Vodafone Cash to: " << MY_PRIVATE_NUMBER << endl;
        cout << "2. Send payment confirmation to the owner." << endl;
        cout << "3. Enter the Activation Key you received below." << endl;
        cout << "===========================================" << endl;
        
        string key;
        cout << "\nEnter Activation Key: ";
        cin >> key;

        if (key == VIP_KEY) {
            ofstream outFile("membership.dat");
            outFile << "PAID";
            outFile.close();
            cout << "\n[SUCCESS] Payment Verified! Access Granted.\n" << endl;
        } else {
            cout << "\n[ERROR] Invalid Key. Access Denied.\n" << endl;
        }
    }
}

// Save a new project to the database file
void saveProject(Project p) {
    ofstream file("database.txt", ios::app);
    if (file.is_open()) {
        file << "Owner: " << p.ownerName << " | Project: " << p.projectName << " | Desc: " << p.description << endl;
        file.close();
        cout << "\n[DONE] Project uploaded successfully!" << endl;
    }
}

// Display all projects from the database file
void showGallery() {
    ifstream file("database.txt");
    string line;
    cout << "\n--- GLOBAL PROJECT GALLERY ---" << endl;
    if (!file.is_open()) {
        cout << "The gallery is currently empty." << endl;
        return;
    }
    while (getline(file, line)) {
        cout << line << endl;
        cout << "-------------------------------------------" << endl;
    }
    file.close();
}

int main() {
    int choice;

    while (true) {
        cout << "\n=========== PROJECT HUB (v1.0) ===========" << endl;
        cout << "1. Upload New Project (Paid Only)" << endl;
        cout << "2. Browse Global Gallery (Paid Only)" << endl;
        cout << "3. Exit" << endl;
        cout << "Choose an option: ";
        cin >> choice;

        if (choice == 1 || choice == 2) {
            // Only allow access if membership.dat contains "PAID"
            if (!isPaidMember()) {
                showPaymentDetails();
            } else {
                if (choice == 1) {
                    Project p;
                    cin.ignore();
                    cout << "Enter Your Name: "; getline(cin, p.ownerName);
                    cout << "Project Title: "; getline(cin, p.projectName);
                    cout << "Short Description: "; getline(cin, p.description);
                    saveProject(p);
                } else {
                    showGallery();
                }
            }
        } else if (choice == 3) {
            cout << "Exiting... Goodbye!" << endl;
            break;
        } else {
            cout << "Invalid option. Please try again." << endl;
        }
    }
    return 0;
}
