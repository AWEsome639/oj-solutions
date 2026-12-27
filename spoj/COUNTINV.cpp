#include <bits/stdc++.h>
using namespace std;

// Function to count inversions using modified merge sort
long long merge_count(vector<int>& a, vector<int>& temp, int left, int right) {
    if (right - left <= 1) return 0;
    int mid = left + (right - left) / 2;
    long long inv = 0;
    inv += merge_count(a, temp, left, mid);
    inv += merge_count(a, temp, mid, right);
    int i = left, j = mid, k = left;
    while (i < mid && j < right) {
        if (a[i] <= a[j]) {
            temp[k++] = a[i++];
        } else {
            temp[k++] = a[j++];
            inv += mid - i;
        }
    }
    while (i < mid) temp[k++] = a[i++];
    while (j < right) temp[k++] = a[j++];
    for (int t = left; t < right; ++t) a[t] = temp[t];
    return inv;
}

int main() {
    string line;
    while (getline(cin, line)) {
        // Remove leading/trailing spaces
        while (!line.empty() && isspace(line.back())) line.pop_back();
        if (line.empty()) continue;
        int n;
        stringstream ss(line);
        ss >> n;
        if (n == 0) break;
        vector<int> a;
        while ((int)a.size() < n) {
            if (!getline(cin, line)) break;
            stringstream s2(line);
            int x;
            while (s2 >> x) a.push_back(x);
        }
        vector<int> temp(n);
        long long ans = merge_count(a, temp, 0, n);
        cout << ans << endl;
    }
    return 0;
}
