#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    set<string> required = {"H", "2B", "3B", "HR"};
    set<string> input;
    for (int i = 0; i < 4; ++i) {
        string s;
        cin >> s;
        input.insert(s);
    }
    if (input == required) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    return 0;
}
