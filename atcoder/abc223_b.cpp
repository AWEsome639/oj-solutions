#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    string S;
    cin >> S;
    int n = S.size();
    string min_str = S, max_str = S;
    // Try all rotations
    for (int i = 1; i < n; ++i) {
        // Left shift: move first i chars to the end
        string rot = S.substr(i) + S.substr(0, i);
        if (rot < min_str) min_str = rot;
        if (rot > max_str) max_str = rot;
    }
    cout << min_str << '\n' << max_str << '\n';
    return 0;
}
