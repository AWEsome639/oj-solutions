#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    int N, K;
    cin >> N >> K;
    string S;
    cin >> S;
    string T = S;
    int cnt = 0;
    for (int i = 0; i < N; ++i) {
        if (S[i] == 'o' && cnt < K) {
            T[i] = 'o';
            ++cnt;
        } else {
            T[i] = 'x';
        }
    }
    cout << T << endl;
    return 0;
}
