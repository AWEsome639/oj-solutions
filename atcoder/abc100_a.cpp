#include <bits/stdc++.h>
using namespace std;
int main() {
    int A, B;
    cin >> A >> B;
    // Necessity: on a 16-cycle at most 8 pieces can be pairwise non-adjacent,
    // so A <= 8 and B <= 8 are required.
    // Sufficiency: take A pieces from the 8 even-indexed pieces (0,2,...,14)
    // and B pieces from the 8 odd-indexed pieces (1,3,...,15). Each parity class
    // is an independent set of the cycle, and the classes are disjoint, so this
    // works for every A <= 8, B <= 8. (Also verified by exhaustive enumeration
    // over all 3^16 colorings for all A+B <= 16.)
    cout << ((A <= 8 && B <= 8) ? "Yay!" : ":(") << '\n';
    return 0;
}
