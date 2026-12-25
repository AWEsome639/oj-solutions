#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, L;
    cin >> N >> L;
    vector<string> S(N);
    for (int i = 0; i < N; ++i) {
        cin >> S[i];
    }
    // Sort strings in lexicographical order
    sort(S.begin(), S.end());
    // Concatenate all strings
    string result;
    for (int i = 0; i < N; ++i) {
        result += S[i];
    }
    cout << result << endl;
    return 0;
}
