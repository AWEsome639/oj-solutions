#include <bits/stdc++.h>
using namespace std;

// Count the number of times "ABC" occurs as a contiguous subsequence in S
int main() {
    int N;
    string S;
    cin >> N >> S;
    int count = 0;
    // Loop through the string, check each substring of length 3
    for (int i = 0; i <= N - 3; ++i) {
        if (S[i] == 'A' && S[i+1] == 'B' && S[i+2] == 'C') {
            ++count;
        }
    }
    cout << count << endl;
    return 0;
}
