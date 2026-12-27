#include <bits/stdc++.h>
using namespace std;

// Recursive function to search for x in arr[l..r]
bool rec_search(const vector<int>& arr, int l, int r, int x) {
    if (l > r) return false; // Base case: not found
    if (arr[l] == x) return true; // Found at left
    return rec_search(arr, l + 1, r, x); // Search rest
}

int main() {
    int T;
    cin >> T;
    for (int t = 1; t <= T; ++t) {
        int N;
        cin >> N;
        vector<int> arr(N);
        for (int i = 0; i < N; ++i) {
            cin >> arr[i];
        }
        int X;
        cin >> X;
        bool found = rec_search(arr, 0, N - 1, X);
        cout << "Case " << t << ": " << (found ? "YES" : "NO") << endl;
    }
    return 0;
}
