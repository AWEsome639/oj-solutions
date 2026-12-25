#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, K;
    string S;
    cin >> N >> K >> S;
    // Lowercase the (K-1)-th character (0-based index)
    S[K-1] = tolower(S[K-1]);
    cout << S << endl;
    return 0;
}
