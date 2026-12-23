#include <bits/stdc++.h>
using namespace std;

// Function to count pairs that sum up to m
int countPairs(vector<long long>& money, long long m) {
    sort(money.begin(), money.end()); // Sort the array
    int left = 0, right = money.size() - 1;
    int count = 0;

    while (left < right) {
        long long sum = money[left] + money[right];
        if (sum == m) {
            count++;
            left++;
            right--;
        } else if (sum < m) {
            left++;
        } else {
            right--;
        }
    }

    return count;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t; // Number of test cases

    while (t--) {
        int n; long long m;
        cin >> n >> m; // Number of friends and price of pizza

        vector<long long> money(n);
        for (int i = 0; i < n; ++i) {
            cin >> money[i]; // Money each friend has
        }

        cout << countPairs(money, m) << '\n';
    }

    return 0;
}
