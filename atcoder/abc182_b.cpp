#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    vector<int> A(N);
    for(int i = 0; i < N; ++i) cin >> A[i];

    int max_gcdness = 0;
    int answer = 2;

    // Try all k from 2 to 1000
    for(int k = 2; k <= 1000; ++k) {
        int cnt = 0;
        for(int i = 0; i < N; ++i) {
            if(A[i] % k == 0) ++cnt;
        }
        if(cnt > max_gcdness) {
            max_gcdness = cnt;
            answer = k;
        }
    }

    cout << answer << endl;
    return 0;
}
