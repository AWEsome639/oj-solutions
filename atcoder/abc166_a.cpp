#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    string S;
    cin >> S;
    // If last week was ABC, this week is ARC; otherwise, ABC
    if (S == "ABC") {
        cout << "ARC" << endl;
    } else {
        cout << "ABC" << endl;
    }
    return 0;
}
