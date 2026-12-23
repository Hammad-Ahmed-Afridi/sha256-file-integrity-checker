#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <openssl/sha.h>

using namespace std;

// Convert binary hash to readable hex string
string toHex(const unsigned char* hash, size_t length) {
    stringstream ss;
    for (size_t i = 0; i < length; ++i) {
        ss << hex << setw(2) << setfill('0') << (int)hash[i];
    }
    return ss.str();
}

// Compute SHA-256 of a file
string computeSHA256(const string& filename) {
    ifstream file(filename, ios::binary);
    if (!file) {
        cerr << "Error: Cannot open file \"" << filename << "\"\n";
        return "";
    }

    SHA256_CTX ctx;
    SHA256_Init(&ctx);

    char buffer[8192];
    while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0) {
        SHA256_Update(&ctx, buffer, file.gcount());
    }

    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256_Final(hash, &ctx);

    return toHex(hash, SHA256_DIGEST_LENGTH);
}

int main() {
    int choice;
    string filename, expectedHash, computedHash;

    cout << "========================================\n";
    cout << "   SHA-256 File Integrity Checker\n";
    cout << "========================================\n";

    while (true) {
        cout << "\n1. Compute SHA-256 hash of a file\n";
        cout << "2. Verify file integrity\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();   // clear newline

        if (choice == 1) {
            cout << "Enter file path: ";
            getline(cin, filename);

            computedHash = computeSHA256(filename);
            if (!computedHash.empty()) {
                cout << "\nSHA-256 Hash:\n" << computedHash << endl;
            }
        }
        else if (choice == 2) {
            cout << "Enter file path: ";
            getline(cin, filename);

            cout << "Enter expected SHA-256 hash: ";
            getline(cin, expectedHash);

            // Convert expected hash to lowercase for comparison
            for (char& c : expectedHash) c = tolower(c);

            computedHash = computeSHA256(filename);
            if (computedHash.empty()) continue;

            cout << "\nComputed Hash : " << computedHash << endl;
            cout << "Expected Hash : " << expectedHash << endl;

            if (computedHash == expectedHash) {
                cout << "\n Result: FILE IS INTACT (hashes match)\n";
            } else {
                cout << "\n Result: FILE HAS BEEN MODIFIED or hash is wrong!\n";
            }
        }
        else if (choice == 3) {
            cout << "Goodbye!\n";
            break;
        }
        else {
            cout << "Invalid choice. Try again.\n";
        }
    }

    return 0;
}