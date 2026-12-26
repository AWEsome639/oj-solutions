#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read N and X
    int N, X;
    cin >> N >> X;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
        --A[i]; // Convert to 0-based index
    }
    vector<bool> visited(N, false);
    int cnt = 0;
    int cur = X - 1; // Convert to 0-based index
    while (!visited[cur]) {
        visited[cur] = true;
        ++cnt;
        cur = A[cur];
    }
    cout << cnt << endl;
    return 0;
}
