#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  vector<long long> nums;
  for (int len = 1; len <= 10; ++len) {
    long long pw[10];
    for (int d = 0; d <= 9; ++d) {
      pw[d] = 1;
      for (int k = 0; k < len; ++k) pw[d] *= d;
    }
    int c[10] = {0};
    vector<long long> found;
    function<void(int, int)> bt = [&](int d, int rem) {
      if (d == 10) {
        if (rem != 0) return;
        long long s = 0;
        for (int i = 0; i <= 9; ++i) s += (long long)c[i] * pw[i];
        long long t = s;
        int dc[10] = {0};
        if (t == 0) dc[0] = 1;
        while (t > 0) { dc[t % 10]++; t /= 10; }
        bool ok = true;
        for (int i = 0; i <= 9; ++i)
          if (dc[i] != c[i]) { ok = false; break; }
        if (ok) found.push_back(s);
        return;
      }
      for (int v = 0; v <= rem; ++v) {
        c[d] = v;
        bt(d + 1, rem - v);
      }
      c[d] = 0;
    };
    bt(0, len);
    for (long long x : found) nums.push_back(x);
  }
  sort(nums.begin(), nums.end());
  nums.erase(unique(nums.begin(), nums.end()), nums.end());

  int T;
  cin >> T;
  for (int tc = 1; tc <= T; ++tc) {
    long long P;
    cin >> P;
    auto it = lower_bound(nums.begin(), nums.end(), P);
    cout << "Case #" << tc << ": " << *it << '\n';
  }
  return 0;
}
