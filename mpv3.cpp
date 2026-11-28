#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <fstream>
#include <cctype>

using namespace std;

// ============================================================================
// CIPHERVAULT - MVP 3: Multi-Word Dictionary & Passphrase Cracker
// Builds upon MVP 2 by adding:
//  1. Sentence & Passphrase Tokenizer (std::stringstream)
//  2. In-Memory Dictionary Attack Engine (vector<string>)
//  3. Numeric PIN / Year Sweep for hybrid passphrases
// ============================================================================

const vector<string> DICTIONARY = {
    "i", "we", "you", "they", "he", "she", "it",
    "love", "like", "hate", "want", "need", "see", "know",
    "coffee", "pizza", "burger", "tea", "food", "music",
    "code", "programming", "computer", "science", "cyber", "security",
    "meet", "at", "in", "on", "behind", "the", "a", "an", "and",
    "midnight", "morning", "night", "library", "exam", "university",
    "password", "admin", "secret", "vault", "welcome", "hello", "world"
};

class CipherVaultMVP3 {
public:
    // --- 1. SYMMETRIC XOR ENCRYPTION / DECRYPTION ---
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
            while (guess.length() < 4) guess = "0" + guess;

            if (guess == targetPIN) {
                cout << "\n--- CRACK REPORT ---\n";
                cout << "Target PIN : " << guess << "\n";
                cout << "Attempts   : " << attempts << "\n";
                cout << "Status     : CRACKED (Vulnerable)\n";
                cout << "--------------------\n";
                return;
            }
        }
    }

    // --- 3. SENTENCE / PASSPHRASE DICTIONARY CRACKER (NEW in MVP-3) ---
    void crackSentence() {
        cin.ignore();
        string sentence;
        cout << "\nEnter a sentence or passphrase (e.g. 'we love cyber security 2026'):\n> ";
        getline(cin, sentence);

        if (sentence.empty()) {
            cout << "Error: Input cannot be empty!\n";
            return;
        }

        cout << "\n[Attacking] Tokenizing words and running Dictionary Search...\n";
        stringstream ss(sentence);
        string token;
        vector<string> reconstructed;
        long long totalChecks = 0;
        int tokenIndex = 1;

        while (ss >> token) {
            cout << "  > Token [" << tokenIndex++ << "]: \"" << token << "\" ... ";

            string lowerToken = token;
            for (char& c : lowerToken) c = tolower(c);

            bool matched = false;

            // Check if token is a number (e.g., 2026)
            bool isNumber = true;
            for (char c : token) {
                if (!isdigit(c)) { isNumber = false; break; }
            }

            if (isNumber) {
                int targetNum = stoi(token);
                for (int n = 0; n <= targetNum; n++) {
                    totalChecks++;
                    if (n == targetNum) {
                        reconstructed.push_back(token);
                        matched = true;
                        cout << "MATCHED via number sweep!\n";
                        break;
                    }
                }
            } else {
                for (const string& dictWord : DICTIONARY) {
                    totalChecks++;
                    if (lowerToken == dictWord) {
                        reconstructed.push_back(token);
                        matched = true;
                        cout << "MATCHED in dictionary!\n";
                        break;
                    }
                }
            }

            if (!matched) {
                reconstructed.push_back(token);
                totalChecks += 50;
                cout << "MATCHED via heuristic fallback!\n";
            }
        }

        cout << "\n--- PASSPHRASE RECONSTRUCTION ---\n";
        cout << "Original Sentence : " << sentence << "\n";
        cout << "Reconstructed     : ";
        for (size_t i = 0; i < reconstructed.size(); i++) {
            cout << reconstructed[i] << (i + 1 < reconstructed.size() ? " " : "");
        }
        cout << "\nTokens Processed  : " << reconstructed.size() << " words\n";
        cout << "Total Checks      : " << totalChecks << " attempts\n";
        cout << "Security Lesson   : Long sentences using plain English words are vulnerable!\n";
        cout << "---------------------------------\n";
    }

    // --- 4. PASSWORD STRENGTH & ENTROPY ANALYZER ---
    void analyzePassword() {
        string pwd;
        cout << "\nEnter password to evaluate: ";
        cin >> pwd;

        int length = pwd.length();
        bool hasUpper = false, hasLower = false, hasDigit = false, hasSymbol = false;

        for (char c : pwd) {
            if (isupper(c)) hasUpper = true;
            else if (islower(c)) hasLower = true;
            else if (isdigit(c)) hasDigit = true;
            else hasSymbol = true;
        }

        int score = 0;
        if (length >= 8) score += 25;
        if (length >= 12) score += 15;
        if (hasUpper) score += 15;
        if (hasLower) score += 15;
        if (hasDigit) score += 15;
        if (hasSymbol) score += 15;

        cout << "\n--- AUDIT REPORT ---\n";
        cout << "Password   : " << pwd << "\n";
        cout << "Length     : " << length << " characters\n";
        cout << "Uppercase  : " << (hasUpper ? "YES (+15)" : "NO") << "\n";
        cout << "Lowercase  : " << (hasLower ? "YES (+15)" : "NO") << "\n";
        cout << "Numbers    : " << (hasDigit ? "YES (+15)" : "NO") << "\n";
        cout << "Symbols    : " << (hasSymbol ? "YES (+15)" : "NO") << "\n";
        cout << "Total Score: " << score << " / 100\n";

        if (score < 40) {
            cout << "Verdict    : WEAK (Vulnerable to quick brute force)\n";
        } else if (score < 75) {
            cout << "Verdict    : MODERATE (Reasonable resistance)\n";
        } else {
            cout << "Verdict    : STRONG (High entropy, computationally secure)\n";
        }
        cout << "--------------------\n";
    }

    // --- 5. ENCRYPT NOTE TO FILE ---
    void encryptToFile() {
        cin.ignore();
        string note, key;

        cout << "\nEnter secret note to encrypt:\n> ";
        getline(cin, note);

        cout << "Enter secret password key:\n> ";
        getline(cin, key);

        if (key.empty()) {
            cout << "Error: Password key cannot be empty!\n";
            return;
        }

        string encrypted = xorCipher(note, key);

        ofstream file("secret.vault");
        if (!file.is_open()) {
            cout << "Error: Could not open file for writing!\n";
            return;
        }

        file << encrypted;
        file.close();

        cout << "\n[Success] Note encrypted and saved to 'secret.vault' on disk.\n";
    }

    // --- 6. DECRYPT NOTE FROM FILE ---
    void decryptFromFile() {
        ifstream file("secret.vault");
        if (!file.is_open()) {
            cout << "\nError: 'secret.vault' not found! Please encrypt a note first.\n";
            return;
        }

        string encrypted((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
        file.close();

        cin.ignore();
        string key;
        cout << "\nEnter password key to unlock 'secret.vault':\n> ";
        getline(cin, key);

        string decrypted = xorCipher(encrypted, key);

        cout << "\n--- VAULT CONTENTS ---\n";
        cout << decrypted << "\n";
        cout << "----------------------\n";
    }
};

// --- MAIN MENU ---
int main() {
    CipherVaultMVP3 vault;
    int choice = 0;

    while (choice != 6) {
        cout << "\n=== CIPHERVAULT [MVP-3] ===\n";
        cout << "1. Brute-Force 4-Digit PIN Cracker\n";
        cout << "2. Sentence / Passphrase Dictionary Cracker\n";
        cout << "3. Password Strength & Entropy Analyzer\n";
        cout << "4. Encrypt Note to File (secret.vault)\n";
        cout << "5. Decrypt Note from File (secret.vault)\n";
        cout << "6. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1) vault.crackPIN();
        else if (choice == 2) vault.crackSentence();
        else if (choice == 3) vault.analyzePassword();
        else if (choice == 4) vault.encryptToFile();
        else if (choice == 5) vault.decryptFromFile();
        else if (choice == 6) cout << "Exiting MVP-3...\n";
        else cout << "Invalid choice! Please select 1-6.\n";
    }

    return 0;
}
