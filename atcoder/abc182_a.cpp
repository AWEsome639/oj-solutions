#include <bits/stdc++.h>
using namespace std;

// twiblr follow limit problem
int main() {
    int A, B;
    cin >> A >> B;
    // Maximum users you can follow
    int max_follow = 2 * A + 100;
    // Extra users you can follow
    cout << max_follow - B << endl;
    return 0;
}
