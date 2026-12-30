#include <bits/stdc++.h>
using namespace std;

/*
  NWERC11B - Bird tree

  The infinite Bird tree is defined co-recursively by
      bird = 1/1
             left subtree  = 1 / (bird + 1)
             right subtree = (1 / bird) + 1
  Every positive reduced rational a/b occurs exactly once.

  To find the path for a/b:
    - if a < b, the fraction is < 1 and lies in the left subtree:
          a/b = 1 / (x + 1)  =>  x = (b - a) / a,  first direction L.
    - if a > b, the fraction is > 1 and lies in the right subtree:
          a/b = 1 / x + 1    =>  x = b / (a - b),  first direction R.
    Continue on the parent fraction x until reaching 1/1.  The directions
    collected in this order are exactly the directions from the root
    (for example 2/5 -> L, 3/2 -> R, 2/1 -> R, 1/1 gives LRR).

  This is the subtractive Euclidean algorithm; the total number of
  steps is the answer length (at most 10000 per test case).
*/

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        long long a, b;
        char slash;
        cin >> a >> slash >> b;
        string ans;
        while (!(a == 1 && b == 1)) {
            if (a < b) {
                ans.push_back('L');
                long long na = b - a;
                b = a;
                a = na;
            } else {
                ans.push_back('R');
                long long nb = a - b;
                a = b;
                b = nb;
            }
        }
        cout << ans << '\n';
    }
    return 0;
}
