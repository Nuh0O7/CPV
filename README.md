# CipherVault

Project Title : CipherVault - Password Auditing, Cracking & Symmetric File Encryption Suite

Project Group ID : [12]

	Team Members 	|  Enrollment
			
[Nuh Abdulrahim]		[25] \ 
[Hardik Rawal] 	[26]

Project Description :

# 1. Overview
CipherVault is a console-based C++ cybersecurity and cryptographic application designed to demonstrate the mechanics of credential vulnerability and symmetric file security. The project bridges the gap between theoretical computer science concepts (permutations, time complexity, bitwise manipulation) and practical software security. It explores how weak credentials fail against modern computing power, demonstrates language-based dictionary attacks on multi-word passphrases, and provides a defensive vault that secures user files using the self-inverting XOR stream cipher.

# 2. Objectives
- Demonstrate exhaustive brute-force search efficiency on numeric PINs and short credentials using sequential permutation loops.
- Illustrate how human linguistic patterns allow dictionary-based tokenization attacks to crack long passphrases in milliseconds.
- Educate users on password entropy through a deterministic 100-point multi-attribute audit algorithm.
- Mathematically prove why high-entropy passwords remain unbreakable against brute-force attacks by benchmarking hardware speed against combinatorial search spaces.
- Implement reliable, persistent file encryption and decryption on disk using standard C++ file streams (`std::ifstream` and `std::ofstream`).

# 3. Key Features
1	Symmetric XOR Stream Cipher	Self-reversing bitwise encryption: `(A ^ B) ^ B = A`
2	Brute-Force PIN Cracker		Exhaustive search across all 10,000 four-digit combinations in <0.001s
3	Passphrase Tokenizer		Deconstructs sentences into individual word tokens via `std::stringstream`
4	Dictionary Attack Engine	Matches sentence tokens against in-memory vocabulary and numeric sweeps
5	Password Entropy Analyzer	100-point audit evaluating length, lowercase, uppercase, digits, and symbols
6	Mathematical Defense Engine	Calculates search space `K^L` and proves why complex credentials take billions of years
7	Hardware Speed Benchmark	Measures real-time CPU throughput in checks-per-second using `<chrono>`
8	Persistent File Vault		Writes encrypted ciphertext to `secret.vault` on disk and decrypts with key
9	Hexadecimal Byte Viewer		Formats raw encrypted binary bytes into readable hexadecimal dumps

Interface: Console (menu-driven)

# MVP-1
A minimal C++ console-based proof-of-concept demonstrating core brute-force search and symmetric encryption without external dependencies:
- **Brute-Force PIN Cracker:** Exhaustive linear search through all 10,000 numeric combinations (`0000`–`9999`).
- **Symmetric XOR Cipher:** In-memory bitwise text scrambling and recovery demonstrating the self-inverting property `(A ^ B) ^ B = A`.
- Menu: 3 options (PIN Cracker, XOR Demonstration, Exit).

# MVP-2
Building upon MVP-1, this version introduces security evaluation and persistent disk storage:
- **Password Strength & Entropy Analyzer:** Evaluates entered passwords across five criteria (length, lowercase, uppercase, digits, symbols) on a 100-point scoring scale.
- **Persistent Disk File Vault:** Implements file streams (`std::ofstream` and `std::ifstream`) to write scrambled ciphertext to `secret.vault` on disk and recover the original plaintext note using the secret key.
- Expanded Menu: 5 options.

# MVP-3
Building upon MVP-2, this version introduces multi-word dictionary attacks and language analysis:
- **Sentence & Passphrase Cracker:** Uses `std::stringstream` to tokenize full multi-word sentences (e.g., `"we love cyber security 2026"`) and tests each word token against an in-memory dictionary vector and numeric sweeps.
- **Linguistic Vulnerability Proof:** Demonstrates that human passphrases, despite high character length, can be broken in fractions of a second when dictionary words are used.
- Expanded Menu: 6 options.

# Final Project Submission
The complete, production-grade cybersecurity suite combining all previous modules with advanced hardware benchmarking and cryptographic defense:
- **Mathematical Defense & Hardware Benchmark:** When a complex password is tested (e.g., `X#9k@Lm$28!qZ^`), the system benchmarks 500,000 permutations in real time, measures CPU throughput (checks/sec), calculates the astronomical search space (`95^14 ≈ 4.87 × 10^27` combinations), and mathematically proves why the credential requires over 45 billion years to break (`🛡️ DEFENSE HOLDING`).
- **Hexadecimal Byte Dumper (`toHex`):** Formats raw encrypted binary bytes into clean hexadecimal representations.
- **Robust Input Handling:** Safe error-recovery routines (`cin.clear()`, `cin.ignore()`) preventing infinite loops on invalid input.
- **High-Precision Telemetry:** Microsecond timing measurements via `std::chrono::high_resolution_clock`.

---

## File Structure

```text
├── mvp1.cpp                     # MVP 1: Minimal proof-of-concept (PIN Cracker & XOR Cipher)
├── mvp2.cpp                     # MVP 2: Strength Analyzer & File Persistence (secret.vault)
├── mvp3.cpp                     # MVP 3: Sentence & Passphrase Dictionary Cracker
├── final_project.cpp            # Final Project: Full Suite with Math Defense & Benchmarking
├── DemoProject.cpp              # Complete project source (executable reference)
├── CMakeLists.txt               # Cross-platform CMake build configuration
├── CipherVault_Presentation.pdf # 8-page presentation slide deck (Canva-ready)
├── CipherVault_Presentation.html# Interactive presentation viewer with speaker notes
└── README.md                    # Project documentation & submission report
```

---

## Compilation & Execution Guide

### On macOS / Linux (Terminal):
```bash
# Compile and run MVP 1
clang++ -std=c++17 mvp1.cpp -o mvp1
./mvp1

# Compile and run MVP 2
clang++ -std=c++17 mvp2.cpp -o mvp2
./mvp2

# Compile and run MVP 3
clang++ -std=c++17 mvp3.cpp -o mvp3
./mvp3

# Compile and run Final Project
clang++ -std=c++17 final_project.cpp -o final_project
./final_project
```

### On Windows (VS Code or Command Prompt):
```cmd
# Using MinGW / g++:
g++ -std=c++17 mvp1.cpp -o mvp1.exe
mvp1.exe

g++ -std=c++17 mvp2.cpp -o mvp2.exe
mvp2.exe

g++ -std=c++17 mvp3.cpp -o mvp3.exe
mvp3.exe

g++ -std=c++17 final_project.cpp -o final_project.exe
final_project.exe
```
