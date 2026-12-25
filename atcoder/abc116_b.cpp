#include <bits/stdc++.h>
using namespace std;

// Collatz sequence repeat detection
int main() {
    int s;
    cin >> s;
    set<int> seen; // store seen numbers
    int curr = s;
    int idx = 1;
    seen.insert(curr);
    while (true) {
        // compute next term
        if (curr % 2 == 0)
            curr /= 2;
        else
            curr = 3 * curr + 1;
        idx++;
        // check if already seen
        if (seen.count(curr)) {
            cout << idx << endl;
            return 0;
        }
        seen.insert(curr);
    }
}
