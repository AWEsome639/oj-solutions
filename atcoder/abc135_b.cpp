#include <bits/stdc++.h>
using namespace std;

// Check if the array is sorted in ascending order
bool is_sorted(const vector<int>& a) {
    for (int i = 1; i < (int)a.size(); ++i) {
        if (a[i-1] > a[i]) return false;
    }
    return true;
}

int main() {
    int N;
    cin >> N;
    vector<int> p(N);
    for (int i = 0; i < N; ++i) cin >> p[i];

    // If already sorted, output YES
    if (is_sorted(p)) {
        cout << "YES" << endl;
        return 0;
    }

    // Try all possible swaps (i < j)
    for (int i = 0; i < N; ++i) {
        for (int j = i+1; j < N; ++j) {
            vector<int> q = p;
            swap(q[i], q[j]);
            if (is_sorted(q)) {
                cout << "YES" << endl;
                return 0;
            }
        }
    }
    cout << "NO" << endl;
    return 0;
}
