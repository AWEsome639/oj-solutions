#include <bits/stdc++.h>
using namespace std;

// Manacher's Algorithm to find the length of the longest palindromic substring
int main() {
    int N;
    cin >> N;
    string s;
    cin >> s;

    // Preprocess: Insert '#' between characters and at ends to handle even/odd length palindromes uniformly
    string t = "@";
    for (char c : s) {
        t += "#";
        t += c;
    }
    t += "#$";
    int M = t.size();

    vector<int> p(M, 0); // p[i]: radius of palindrome centered at i
    int center = 0, right = 0;
    int max_len = 0;

    for (int i = 1; i < M - 1; ++i) {
        int mirror = 2 * center - i;
        if (i < right)
            p[i] = min(right - i, p[mirror]);
        // Expand around center i
        while (t[i + 1 + p[i]] == t[i - 1 - p[i]])
            ++p[i];
        // Update center and right boundary if expanded past right
        if (i + p[i] > right) {
            center = i;
            right = i + p[i];
        }
        // Update max palindrome length
        if (p[i] > max_len)
            max_len = p[i];
    }

    cout << max_len << endl;
    return 0;
}
