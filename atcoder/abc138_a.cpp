#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int a;
    string s;
    cin >> a >> s;
    // If a is not less than 3200, print s; else print "red"
    if (a >= 3200) {
        cout << s << endl;
    } else {
        cout << "red" << endl;
    }
    return 0;
}
