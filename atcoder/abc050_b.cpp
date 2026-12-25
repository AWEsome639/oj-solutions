#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    vector<int> T(N);
    for (int i = 0; i < N; ++i) {
        cin >> T[i];
    }
    int M;
    cin >> M;
    for (int i = 0; i < M; ++i) {
        int P, X;
        cin >> P >> X;
        // Copy the original times
        vector<int> temp = T;
        // Replace the time for problem P-1 with X
        temp[P - 1] = X;
        // Calculate the total time
        int sum = 0;
        for (int j = 0; j < N; ++j) {
            sum += temp[j];
        }
        cout << sum << endl;
    }
    return 0;
}
