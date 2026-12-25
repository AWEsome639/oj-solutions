#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    string S;
    cin >> N >> S;

    int x = 0; // initial value
    int max_x = 0; // maximum value seen

    for (char c : S) {
        if (c == 'I') {
            x += 1;
        } else if (c == 'D') {
            x -= 1;
        }
        if (x > max_x) {
            max_x = x;
        }
    }

    cout << max_x << endl;
    return 0;
}
