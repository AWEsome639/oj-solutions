#include <bits/stdc++.h>
using namespace std;

int main() {
    string binary;
    cin >> binary;
    long long decimal = 0;
    for (char c : binary) {
        decimal = decimal * 2 + (c - '0');
    }
    cout << decimal << endl;
    return 0;
}
