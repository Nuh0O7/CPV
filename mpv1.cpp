#include <iostream>
#include <string>

using namespace std;

// ============================================================================
// CIPHERVAULT - MVP 1: Proof of Concept
// Focus: Basic Brute-Force PIN Search & In-Memory XOR Symmetric Cipher
// ============================================================================

class CipherVaultMVP1 {
public:
    // --- 1. SYMMETRIC XOR ENCRYPTION / DECRYPTION ---
    // (A ^ B) ^ B = A (Self-inverting bitwise property)
    string xorCipher(const string& text, const string& key) {
        if (key.empty()) return text;
        string output = text;
        for (size_t i = 0; i < text.length(); i++) {
            output[i] = text[i] ^ key[i % key.length()];
        }
        return output;
    }

    // --- 2. BRUTE-FORCE 4-DIGIT PIN CRACKER ---
    void crackPIN() {
        string targetPIN;
        cout << "\nEnter 4-digit PIN to crack (0000 - 9999): ";
        cin >> targetPIN;

        // Input validation
        if (targetPIN.length() != 4) {
            cout << "Error: PIN must be exactly 4 digits!\n";
            return;
        }
        for (char c : targetPIN) {
            if (!isdigit(c)) {
                cout << "Error: Only numeric digits are allowed!\n";
                return;
            }
        }

        cout << "[Attacking] Searching all 10,000 combinations...\n";
        long long attempts = 0;

        for (int i = 0; i <= 9999; i++) {
            attempts++;
            string guess = to_string(i);
            while (guess.length() < 4) guess = "0" + guess; // Format: 7 -> 0007

            if (guess == targetPIN) {
                cout << "\n--- CRACK REPORT ---" << "\n";
                cout << "Target PIN : " << guess << "\n";
                cout << "Attempts   : " << attempts << "\n";
                cout << "Status     : CRACKED (Vulnerable)\n";
                cout << "--------------------\n";
                return;
            }
        }
    }

    // --- 3. XOR TEXT ENCRYPT / DECRYPT DEMO ---
    void demonstrateXOR() {
        cin.ignore();
        string text, key;

        cout << "\nEnter plaintext message: ";
        getline(cin, text);

        cout << "Enter secret password key: ";
        getline(cin, key);

        if (key.empty()) {
            cout << "Error: Key cannot be empty!\n";
            return;
        }

        string encrypted = xorCipher(text, key);
        string decrypted = xorCipher(encrypted, key);

        cout << "\n--- CIPHER REPORT ---\n";
        cout << "Original   : " << text << "\n";
        cout << "Key Used   : " << key << "\n";
        cout << "Encrypted  : " << encrypted << " (Raw bit-shifted output)\n";
        cout << "Decrypted  : " << decrypted << " (Self-inverted with key)\n";
        cout << "---------------------\n";
    }
};

// --- MAIN MENU ---
int main() {
    CipherVaultMVP1 vault;
    int choice = 0;

    while (choice != 3) {
        cout << "\n=== CIPHERVAULT [MVP-1] ===\n";
        cout << "1. Brute-Force 4-Digit PIN Cracker\n";
        cout << "2. Symmetric XOR Encrypt / Decrypt Text\n";
        cout << "3. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1) vault.crackPIN();
        else if (choice == 2) vault.demonstrateXOR();
        else if (choice == 3) cout << "Exiting MVP-1...\n";
        else cout << "Invalid choice! Please select 1-3.\n";
    }

    return 0;
}
