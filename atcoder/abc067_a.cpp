#include <bits/stdc++.h>
using namespace std;

// Check if n can be divided equally among 3 goats
bool can_divide(int n) {
    return n % 3 == 0 && n >= 3;
}

int main() {
    int A, B;
    cin >> A >> B;
    if (can_divide(A) || can_divide(B) || can_divide(A + B)) {
        cout << "Possible" << endl;
    } else {
        cout << "Impossible" << endl;
    }
    return 0;
}
