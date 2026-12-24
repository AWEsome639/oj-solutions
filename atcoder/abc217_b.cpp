#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read the three input strings
    string s1, s2, s3;
    cin >> s1 >> s2 >> s3;

    // All possible contest series
    vector<string> all = {"ABC", "ARC", "AGC", "AHC"};

    // Use a set to store the input strings
    set<string> input = {s1, s2, s3};

    // Find and print the missing contest series
    for (const string& s : all) {
        if (input.count(s) == 0) {
            cout << s << endl;
            break;
        }
    }

    return 0;
}
