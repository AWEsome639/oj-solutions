#include <bits/stdc++.h>
using namespace std;

string octalToHex(const string &octal) {
    // Step 1: Convert octal to binary
    string binary;
    for (char c : octal) {
        int digit = c - '0';
        string bin = bitset<3>(digit).to_string(); // Convert each octal digit to 3-bit binary
        binary += bin;
    }

    // Remove leading zeros in binary representation
    size_t firstOne = binary.find('1');
    if (firstOne == string::npos) {
        // If no '1' is found, the number is zero
        return "0";
    }
    binary = binary.substr(firstOne);

    // Step 2: Pad binary to make its length a multiple of 4
    int padding = (4 - binary.size() % 4) % 4;
    binary = string(padding, '0') + binary;

    // Step 3: Convert binary to hexadecimal
    string hex;
    for (size_t i = 0; i < binary.size(); i += 4) {
        string nibble = binary.substr(i, 4); // Take 4 bits at a time
        int value = stoi(nibble, nullptr, 2); // Convert 4-bit binary to decimal
        if (value < 10) {
            hex += char('0' + value); // 0-9
        } else {
            hex += char('a' + (value - 10)); // a-f
        }
    }

    return hex;
}

int main() {
    string s;
    cin >> s;
    cout << octalToHex(s) << endl;
    return 0;
}
