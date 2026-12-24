#include <bits/stdc++.h>
using namespace std;

int main() {
    string S;
    cin >> S;
    bool hasA = false, hasB = false;
    for (char c : S) {
        if (c == 'A') hasA = true;
        if (c == 'B') hasB = true;
    }
    if (hasA && hasB) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }
    return 0;
}
