#include <iostream>
#include <vector>
#include <fstream>
#include <unordered_map>
#include <cstdlib>
#include <ctime>
#include <windows.h>
using namespace std;

void color(int c) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

class Credential {
public:
    string website;
    string username;
    string password;
};

vector<Credential> vault;
unordered_map<string, int> indexMap;
bool loggedIn = false;

void logo() {

    color(11);

    cout << "\n";
    cout << "========================================\n";
    cout << "           SECUREVAULT 1.0\n";
    cout << "     Cyber Security Password Manager\n";
    cout << "========================================\n";

    color(15);
}

bool login() {
    string pass;
    color(14);
    cout << "Enter Master Password: ";
    color(15);
    cin >> pass;

    if (pass == "Secure123") {
        color(10);
        cout << "Login Successful!\n";
        color(15);
        loggedIn = true;
        return true;
    } else {
        color(12);
        cout << "Access Denied!\n";
        color(15);
        return false;
    }
}
string encryptPassword(string password) {

    for (int i = 0; i < password.length(); i++) {
        password[i] = password[i] + 3;
    }

    return password;
}
string decryptPassword(string password) {

    for (int i = 0; i < password.length(); i++) {
        password[i] = password[i] - 3;
    }

    return password;
}
void saveToFile() {
    ofstream file("vault.txt");

    for (auto c : vault) {
       file << c.website << " "
      << c.username << " "
      << encryptPassword(c.password) << endl;
    }

    file.close();
}

void loadFromFile() {

    ifstream file("vault.txt");

    Credential c;

    while(file >> c.website >> c.username >> c.password) {

        vault.push_back(c);
        indexMap[c.website] = vault.size() - 1;

    }

    file.close();
}
void rebuildIndexMap() {
    indexMap.clear();

    for (int i = 0; i < vault.size(); i++) {
        indexMap[vault[i].website] = i;
    }
}
void addCredential() {
    Credential c;

    cout << "Website: ";
    cin >> c.website;

    cout << "Username: ";
    cin >> c.username;

    cout << "Password: ";
    cin >> c.password;

    vault.push_back(c);
    indexMap[c.website] = vault.size() - 1;
    saveToFile();

    color(10);
    cout << "Credential Added Successfully!\n";
    color(15);
}
void viewCredentials() {
    cout << "VIEW FUNCTION CALLED\n";
    if (vault.empty()) {
        color(12);
        cout << "No credentials saved yet!\n";
        color(15);
        return;
    }

    color(11);
    cout << "\n===== Saved Credentials =====\n";
    color(15);

    for (int i = 0; i < vault.size(); i++) {
        cout << "\nCredential " << i + 1 << endl;
        cout << "Website : " << vault[i].website << endl;
        cout << "Username: " << vault[i].username << endl;
        cout << "Password: " << vault[i].password << endl;
    }
    cout << "\nPress Enter to continue...";
cin.ignore();
cin.get();
}
void searchCredential() {

    string site;

    cout << "Enter Website to Search: ";
    cin >> site;

    if (indexMap.find(site) != indexMap.end()) {

        int idx = indexMap[site];

        color(10);
        cout << "\nCredential Found:\n";
        color(15);

        cout << "Website : " << vault[idx].website << endl;
        cout << "Username: " << vault[idx].username << endl;
        cout << "Password: "
             << decryptPassword(vault[idx].password)
             << endl;
    }
    else {

        color(12);
        cout << "Credential Not Found!\n";
        color(15);
    }

    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}

void updateCredential() {
    string site;
    cout << "Enter Website to Update: ";
    cin >> site;

    for (auto &c : vault) {
        if (c.website == site) {
            cout << "New Username: ";
            cin >> c.username;

            cout << "New Password: ";
            cin >> c.password;

            
            saveToFile();
            rebuildIndexMap();
            color(10);
            cout << "Credential Updated Successfully!\n";
            color(15);
            return;
        }
    }

    color(12);
    cout << "Credential Not Found!\n";
    color(15);
}

void deleteCredential() {
    string site;
    cout << "Enter Website to Delete: ";
    cin >> site;

    for (int i = 0; i < vault.size(); i++) {
        if (vault[i].website == site) {
            vault.erase(vault.begin() + i);
            saveToFile();
           rebuildIndexMap();           

            color(10);
            cout << "Credential Deleted Successfully!\n";
            color(15);
            return;
        }
    }

    color(12);
    cout << "Credential Not Found!\n";
    color(15);
}

string generatePassword(int length) {
    string upper = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    string lower = "abcdefghijklmnopqrstuvwxyz";
    string digits = "0123456789";
    string special = "!@#$%^&*";

    string all = upper + lower + digits + special;
    string password = "";

    if (length < 8) {
        return "Length should be at least 8";
    }

    password += upper[rand() % upper.length()];
    password += lower[rand() % lower.length()];
    password += digits[rand() % digits.length()];
    password += special[rand() % special.length()];

    for (int i = 4; i < length; i++) {
        password += all[rand() % all.length()];
    }

    return password;
}

bool isStrong(string pass) {
    bool upper = false, lower = false, digit = false, special = false;

    if (pass.length() < 8) return false;

    for (char ch : pass) {
        if (isupper(ch)) upper = true;
        else if (islower(ch)) lower = true;
        else if (isdigit(ch)) digit = true;
        else special = true;
    }

    return upper && lower && digit && special;
}

void securityAudit() {
    int weak = 0, strong = 0;
    unordered_map<string, int> freq;

    color(11);
    cout << "\n====================================\n";
    cout << "        SECURITY DASHBOARD\n";
    cout << "====================================\n";
    color(15);

    for (auto c : vault) {
        string realPass = decryptPassword(c.password);
        freq[realPass]++;

        cout << c.website << " : ";

        if (isStrong(realPass)) {
            color(10);
            cout << "Strong\n";
            strong++;
        } else {
            color(12);
            cout << "Weak\n";
            weak++;
        }

        color(15);
    }

    int reused = 0;
    for (auto p : freq) {
        if (p.second > 1) reused++;
    }

    int score = 100;
    score -= weak * 15;
    score -= reused * 10;

    if (score < 0) score = 0;

    string risk;

    if (score >= 80) {
        risk = "LOW RISK";
    } else if (score >= 50) {
        risk = "MEDIUM RISK";
    } else {
        risk = "HIGH RISK";
    }

    cout << "\nTotal Accounts   : " << vault.size() << endl;
    cout << "Strong Passwords : " << strong << endl;
    cout << "Weak Passwords   : " << weak << endl;
    cout << "Reused Passwords : " << reused << endl;

    color(14);
    cout << "Security Score   : " << score << "/100" << endl;
    color(15);

    if (risk == "LOW RISK") color(10);
    else if (risk == "MEDIUM RISK") color(14);
    else color(12);

    cout << "Risk Level       : " << risk << endl;
    color(15);

    cout << "====================================\n";

    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}
void exportReport() {
    ofstream file("security_report.txt");

    int weak = 0, strong = 0;
    unordered_map<string, int> freq;

    for (auto c : vault) {
        freq[c.password]++;

        if (isStrong(c.password)) strong++;
        else weak++;
    }

    int reused = 0;
    for (auto p : freq) {
        if (p.second > 1) reused++;
    }

    int score = 100 - weak * 15 - reused * 10;
    if (score < 0) score = 0;

    file << "====================================\n";
    file << "        SECURITY AUDIT REPORT\n";
    file << "====================================\n\n";
    file << "Total Accounts : " << vault.size() << endl;
    file << "Strong Passwords: " << strong << endl;
    file << "Weak Passwords  : " << weak << endl;
    file << "Reused Passwords: " << reused << endl;
    file << "Security Score  : " << score << "/100\n";

    file.close();

    color(10);
    cout << "Report exported as security_report.txt\n";
    color(15);
}

void menu() {
    int choice;

    do {
        logo();

        cout << "1. Login\n";
        cout << "2. Add Credential\n";
        cout << "3. View Credentials\n";
        cout << "4. Search Credential\n";
        cout << "5. Update Credential\n";
        cout << "6. Delete Credential\n";
        cout << "7. Generate Strong Password\n";
        cout << "8. Security Audit\n";
        cout << "9. Export Report\n";
        cout << "10. Logout\n";

        color(14);
        cout << "Enter Choice: ";
        color(15);
        cin >> choice;

        if (choice != 1 && !loggedIn) {
            color(12);
            cout << "Please login first!\n";
            color(15);
            continue;
        }

        switch (choice) {
            case 1:
                login();
                break;

            case 2:
                addCredential();
                break;

            case 3:
               viewCredentials();
               break;

            case 4:
               searchCredential();
               break;

            case 5:
                updateCredential();
                break;

            case 6:
                deleteCredential();
                break;

            case 7: {
                 int len;

                  cout << "Enter password length: ";
                  cin >> len;

                  string newPass = generatePassword(len);

                 color(10);
                cout << "\nGenerated Password: " << newPass << endl;
                color(15);

                 cout << "\nPress Enter to continue...";
                 cin.ignore();
                cin.get();

                   break;
                 }  
            

            case 8:
                securityAudit();
                break;

            case 9:
                exportReport();
                break;

            case 10:
                color(11);
                cout << "Logged Out. Thank you for using SecureVault!\n";
                color(15);
                loggedIn = false;
                break;

            default:
                color(12);
                cout << "Invalid Choice!\n";
                color(15);
        }

    } while (choice != 10);
}

int main() {

    srand(time(0));

    loadFromFile();

    menu();

    return 0;
}

