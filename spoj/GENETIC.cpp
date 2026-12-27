#include <bits/stdc++.h>
using namespace std;

int main() {
    // Generate infinite ternary square-free word using morphism:
    // 0 -> "012", 1 -> "02", 2 -> "1"
    string s = "0";
    while ((int)s.size() < 5000) {
        string t;
        for (char c : s) {
            if (c == '0') t += "012";
            else if (c == '1') t += "02";
            else t += "1";
        }
        s = t;
    }
    // Map 0->'N', 1->'O', 2->'P'
    string genome;
    for (char c : s) {
        if (c == '0') genome += 'N';
        else if (c == '1') genome += 'O';
        else genome += 'P';
    }
    int n;
    while (cin >> n) {
        if (n == 0) break;
        if (n <= 5000) {
            cout << genome.substr(0, n) << "\n";
        } else {
            // Should not happen per constraints, but just in case
            cout << "\n";
        }
    }
    return 0;
}
