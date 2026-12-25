#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    set<char> colors;
    for (int i = 0; i < N; ++i) {
        string s;
        cin >> s;
        colors.insert(s[0]);
    }
    if (colors.size() == 3) {
        cout << "Three" << endl;
    } else {
        cout << "Four" << endl;
    }
    return 0;
}
