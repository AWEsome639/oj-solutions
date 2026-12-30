#include <bits/stdc++.h>
using namespace std;

/*
  NSQUARE - NSquare Sum ( Easy )

  For a given N, find the smallest non-negative integer x that cannot be
  written as a sum of exactly N squares of non-negative integers.

  N = 1: 0 and 1 are squares; 2 is the smallest non-square.       -> x = 2
  N = 2: 0,1,2 = 1^2+1^2 are ok; 3 is not a sum of two squares.   -> x = 3
  N = 3: Legendre's three-square theorem: non-representable numbers
         are exactly those of the form 4^a * (8b + 7); the smallest
         one is 7.                                                 -> x = 7
  N >= 4: by Lagrange's four-square theorem every non-negative
          integer is a sum of four squares; padding with zeros gives
          a sum of exactly N squares. No such x exists.          -> Impossible

  Input consists of pairs (N, P) until EOF; print x mod P per pair.
*/

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long N, P;
    while (cin >> N >> P) {
        if (N >= 4) {
            cout << "Impossible\n";
        } else if (N == 1) {
            cout << (2 % P) << '\n';
        } else if (N == 2) {
            cout << (3 % P) << '\n';
        } else { // N == 3
            cout << (7 % P) << '\n';
        }
    }
    return 0;
}
