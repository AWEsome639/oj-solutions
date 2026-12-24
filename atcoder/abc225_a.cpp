#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    string S;
    cin >> S;

    // Count frequency of each character
    map<char, int> freq;
    for (char c : S) {
        freq[c]++;
    }

    // Calculate number of unique permutations: 3! / (freq1! * freq2! * ...)
    int numerator = 6; // 3! = 6
    int denominator = 1;
    for (auto p : freq) {
        // For each character, multiply denominator by its factorial
        int f = p.second;
        if (f == 2) denominator *= 2; // 2! = 2
        else if (f == 3) denominator *= 6; // 3! = 6
        // f == 1: 1! = 1, so denominator *= 1 (no effect)
    }

    cout << numerator / denominator << endl;
    return 0;
}
