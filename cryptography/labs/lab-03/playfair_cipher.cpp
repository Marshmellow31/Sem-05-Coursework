#include <iostream>
#include <string>
#include <cctype>

using namespace std;

// The Playfair cipher uses one 5 by 5 table. I and J share one cell.
char keyMatrix[5][5];

// Remove spaces, punctuation, and change all letters to uppercase.
// J is changed to I because the matrix has only 25 cells.
string cleanText(string text) {
    string cleaned = "";

    for (char ch : text) {
        if (isalpha(static_cast<unsigned char>(ch))) {
            ch = toupper(static_cast<unsigned char>(ch));

            if (ch == 'J') {
                ch = 'I';
            }

            cleaned += ch;
        }
    }

    return cleaned;
}

// Put the key first, then the remaining letters of the alphabet, into the matrix.
void createKeyMatrix(string key) {
    bool alreadyUsed[26] = {false};
    key = cleanText(key);
    int position = 0;

    // Add letters from the key. Repeated letters are skipped.
    for (char ch : key) {
        if (!alreadyUsed[ch - 'A']) {
            keyMatrix[position / 5][position % 5] = ch;
            alreadyUsed[ch - 'A'] = true;
            position++;
        }
    }

    // J is not stored separately because I and J are combined.
    alreadyUsed['J' - 'A'] = true;

    // Fill the empty cells with unused alphabet letters.
    for (char ch = 'A'; ch <= 'Z'; ch++) {
        if (!alreadyUsed[ch - 'A']) {
            keyMatrix[position / 5][position % 5] = ch;
            alreadyUsed[ch - 'A'] = true;
            position++;
        }
    }
}

void showKeyMatrix() {
    cout << "\n5 x 5 Key Matrix (I/J are together):\n";

    for (int row = 0; row < 5; row++) {
        for (int column = 0; column < 5; column++) {
            cout << keyMatrix[row][column] << ' ';
        }
        cout << '\n';
    }
}

// Make pairs for Playfair. If a pair contains two same letters, insert X.
// An X is also added when there is one letter left at the end.
string makePairs(string text) {
    text = cleanText(text);
    string pairedText = "";
    int i = 0;

    while (i < static_cast<int>(text.length())) {
        char first = text[i];
        char second;

        if (i + 1 == static_cast<int>(text.length())) {
            second = 'X';                 // Last letter has no partner.
            i++;
        } else if (first == text[i + 1]) {
            second = 'X';                 // Same letters cannot be in one pair.
            i++;                          // Keep the second same letter for next pair.
        } else {
            second = text[i + 1];
            i += 2;
        }

        pairedText += first;
        pairedText += second;
    }

    return pairedText;
}

// Find the row and column of a letter in the key matrix.
void findPosition(char letter, int &row, int &column) {
    if (letter == 'J') {
        letter = 'I';
    }

    for (row = 0; row < 5; row++) {
        for (column = 0; column < 5; column++) {
            if (keyMatrix[row][column] == letter) {
                return;
            }
        }
    }
}

// Encrypt one pair using the three Playfair rules.
string encryptPair(char first, char second) {
    int row1, column1, row2, column2;
    findPosition(first, row1, column1);
    findPosition(second, row2, column2);

    if (row1 == row2) { // Same row: take the letter on the right.
        return string(1, keyMatrix[row1][(column1 + 1) % 5]) +
               keyMatrix[row2][(column2 + 1) % 5];
    }

    if (column1 == column2) { // Same column: take the letter below.
        return string(1, keyMatrix[(row1 + 1) % 5][column1]) +
               keyMatrix[(row2 + 1) % 5][column2];
    }

    // Rectangle rule: use the other corner in each letter's own row.
    return string(1, keyMatrix[row1][column2]) + keyMatrix[row2][column1];
}

// Decryption uses the reverse direction for same-row and same-column pairs.
string decryptPair(char first, char second) {
    int row1, column1, row2, column2;
    findPosition(first, row1, column1);
    findPosition(second, row2, column2);

    if (row1 == row2) {
        return string(1, keyMatrix[row1][(column1 + 4) % 5]) +
               keyMatrix[row2][(column2 + 4) % 5];
    }

    if (column1 == column2) {
        return string(1, keyMatrix[(row1 + 4) % 5][column1]) +
               keyMatrix[(row2 + 4) % 5][column2];
    }

    return string(1, keyMatrix[row1][column2]) + keyMatrix[row2][column1];
}

string encrypt(string preparedPlaintext) {
    string ciphertext = "";

    for (int i = 0; i < static_cast<int>(preparedPlaintext.length()); i += 2) {
        ciphertext += encryptPair(preparedPlaintext[i], preparedPlaintext[i + 1]);
    }

    return ciphertext;
}

string decrypt(string ciphertext) {
    string plaintext = "";

    for (int i = 0; i < static_cast<int>(ciphertext.length()); i += 2) {
        plaintext += decryptPair(ciphertext[i], ciphertext[i + 1]);
    }

    return plaintext;
}

// This prints spaces between every two letters so pairs are easy to read.
void printPairs(string text) {
    for (int i = 0; i < static_cast<int>(text.length()); i += 2) {
        cout << text[i] << text[i + 1] << ' ';
    }
    cout << '\n';
}

int main() {
    string key, plaintext;

    cout << "========== PLAYFAIR CIPHER ==========" << "\n";
    cout << "Enter the secret key: ";
    getline(cin, key);

    cout << "Enter the plaintext: ";
    getline(cin, plaintext);

    if (cleanText(key).empty() || cleanText(plaintext).empty()) {
        cout << "Please enter at least one alphabet letter for both key and plaintext.\n";
        return 0;
    }

    createKeyMatrix(key);
    string preparedPlaintext = makePairs(plaintext);
    string ciphertext = encrypt(preparedPlaintext);
    string decryptedText = decrypt(ciphertext);

    showKeyMatrix();
    cout << "\nProcessed plaintext pairs: ";
    printPairs(preparedPlaintext);
    cout << "Ciphertext pairs         : ";
    printPairs(ciphertext);
    cout << "Decrypted text pairs     : ";
    printPairs(decryptedText);

    cout << "\nNote: X may appear in decrypted text because it is used to split repeated letters\n"
            "or to complete the final pair. I and J are treated as the same letter.\n";

    return 0;
}
