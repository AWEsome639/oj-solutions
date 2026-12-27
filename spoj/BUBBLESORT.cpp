#include <bits/stdc++.h>
using namespace std;

// Function to count inversions using modified merge sort
long long merge_count(vector<int>& arr, vector<int>& temp, int left, int right) {
    if (left >= right) return 0;
    int mid = (left + right) / 2;
    long long inv_count = 0;
    inv_count += merge_count(arr, temp, left, mid);
    inv_count += merge_count(arr, temp, mid + 1, right);

    int i = left, j = mid + 1, k = left;
    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
            inv_count += (mid - i + 1);
        }
    }
    while (i <= mid) temp[k++] = arr[i++];
    while (j <= right) temp[k++] = arr[j++];
    for (int l = left; l <= right; ++l) arr[l] = temp[l];
    return inv_count;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    const int MOD = 10000007;
    for (int tc = 1; tc <= T; ++tc) {
        int N;
        cin >> N;
        vector<int> arr(N), temp(N);
        for (int i = 0; i < N; ++i) cin >> arr[i];
        long long swaps = merge_count(arr, temp, 0, N - 1) % MOD;
        cout << "Case " << tc << ": " << swaps << '\n';
    }
    return 0;
}
