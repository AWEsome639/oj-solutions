#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    string S;
    cin >> N >> S;
    // Check if the N-th day is sunny ('o')
    if (S[N - 1] == 'o') {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    return 0;
}
