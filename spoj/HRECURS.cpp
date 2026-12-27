#include <bits/stdc++.h>
using namespace std;

// Recursive function to sum elements of a vector from index l to r-1
int recursive_sum(const vector<int>& v, int l, int r) {
    if (l == r) return 0; // base case: empty range
    return v[l] + recursive_sum(v, l + 1, r);
}

int main() {
    int T;
    cin >> T;
    for (int case_num = 1; case_num <= T; ++case_num) {
        int N;
        cin >> N;
        vector<int> arr(N);
        for (int i = 0; i < N; ++i) {
            cin >> arr[i];
        }
        int sum = recursive_sum(arr, 0, N);
        cout << "Case " << case_num << ": " << sum << endl;
    }
    return 0;
}
