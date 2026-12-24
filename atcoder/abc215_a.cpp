#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    string S;
    cin >> S;
    // Check if S matches exactly "Hello,World!"
    if (S == "Hello,World!") {
        cout << "AC" << endl;
    } else {
        cout << "WA" << endl;
    }
    return 0;
}
