#include <bits/stdc++.h>
using namespace std;

int main() {
    // Read the string S
    string S;
    cin >> S;
    // Read positions a and b
    int a, b;
    cin >> a >> b;
    // Convert to 0-based indices
    --a;
    --b;
    // Swap the a-th and b-th characters
    swap(S[a], S[b]);
    // Output the result
    cout << S << endl;
    return 0;
}
