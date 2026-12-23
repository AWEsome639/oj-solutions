#include <bits/stdc++.h>
using namespace std;

void generate_permutations(vector<int>& nums, vector<int>& current, vector<bool>& used, int k) {
    if (current.size() == k) {
        for (int i = 0; i < k; ++i) {
            if (i > 0) cout << " ";
            cout << current[i];
        }
        cout << "\n";
        return;
    }
    for (int i = 0; i < nums.size(); ++i) {
        if (!used[i]) {
            used[i] = true;
            current.push_back(nums[i]);
            generate_permutations(nums, current, used, k);
            current.pop_back();
            used[i] = false;
        }
    }
}

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> nums(n);
    for (int i = 0; i < n; ++i) nums[i] = i + 1;
    vector<int> current;
    vector<bool> used(n, false);
    generate_permutations(nums, current, used, k);
    return 0;
}
