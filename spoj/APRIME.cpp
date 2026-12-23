#include <bits/stdc++.h>
using namespace std;

// Check if a number is prime (for small numbers up to 10000)
bool is_prime(int x) {
    if (x < 2) return false;
    for (int i = 2; i*i <= x; ++i)
        if (x % i == 0) return false;
    return true;
}

// Precompute composite table for all possible sums up to 2000*10
vector<bool> precompute_composite(int max_sum) {
    vector<bool> is_composite(max_sum + 1, false);
    for (int i = 2; i <= max_sum; ++i)
        is_composite[i] = !is_prime(i);
    return is_composite;
}

int n, m, d, len;
vector<int> seq, nums;
vector<bool> used;
vector<bool> is_composite;
bool found;

// Check if the last k elements of seq sum to a composite number
bool check_last_k(int k) {
    int sum = 0;
    for (int i = seq.size() - k; i < (int)seq.size(); ++i)
        sum += seq[i];
    return is_composite[sum];
}

// Backtracking search for lex smallest sequence
void dfs(int depth) {
    if (found) return;
    if (depth == len) {
        found = true;
        return;
    }
    for (int i = 0; i < len; ++i) {
        if (used[i]) continue;
        seq.push_back(nums[i]);
        bool ok = true;
        // For each k = 2..d, check last k elements
        for (int k = 2; k <= d && ok && depth + 1 >= k; ++k) {
            if (!check_last_k(k)) ok = false;
        }
        if (ok) {
            used[i] = true;
            dfs(depth + 1);
            if (found) return;
            used[i] = false;
        }
        seq.pop_back();
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    // Precompute composite table up to 10000 (max sum for d=10, m=1000)
    is_composite = precompute_composite(10000);

    while (cin >> n >> m >> d) {
        if (n == 0 && m == 0 && d == 0) break;
        len = m - n + 1;
        nums.clear();
        for (int i = n; i <= m; ++i) nums.push_back(i);
        used.assign(len, false);
        seq.clear();
        found = false;
        dfs(0);
        if (!found) {
            cout << "No anti-prime sequence exists." << endl;
        } else {
            for (int i = 0; i < len; ++i) {
                if (i) cout << ",";
                cout << seq[i];
            }
            cout << endl;
        }
    }
    return 0;
}
