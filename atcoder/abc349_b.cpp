#include <bits/stdc++.h>
using namespace std;

// Check if the string is a good string according to the problem statement
int main() {
    string S;
    cin >> S;

    // Count frequency of each letter
    int freq[26] = {0};
    for (char c : S) {
        freq[c - 'a']++;
    }

    // Map: count -> how many different letters have this count
    map<int, int> count_map;
    for (int i = 0; i < 26; ++i) {
        if (freq[i] > 0) {
            count_map[freq[i]]++;
        }
    }

    // For i from 1 up to max frequency, check the condition
    int max_freq = 0;
    for (int i = 0; i < 26; ++i) {
        if (freq[i] > max_freq) max_freq = freq[i];
    }

    bool good = true;
    for (int i = 1; i <= max_freq; ++i) {
        int cnt = 0;
        if (count_map.count(i)) cnt = count_map[i];
        if (cnt != 0 && cnt != 2) {
            good = false;
            break;
        }
    }

    cout << (good ? "Yes" : "No") << endl;
    return 0;
}
