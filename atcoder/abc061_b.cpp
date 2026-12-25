#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, M;
    cin >> N >> M;
    vector<int> deg(N, 0); // degree of each city

    for (int i = 0; i < M; ++i) {
        int a, b;
        cin >> a >> b;
        // Decrement by 1 for 0-based indexing
        --a;
        --b;
        deg[a]++;
        deg[b]++;
    }

    // Output the degree of each city
    for (int i = 0; i < N; ++i) {
        cout << deg[i] << '\n';
    }

    return 0;
}
