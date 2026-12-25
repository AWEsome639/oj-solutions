#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    string s;
    cin >> s;
    // replace commas with spaces
    for (char &c : s) {
        if (c == ',') c = ' ';
    }
    cout << s << endl;
    return 0;
}
