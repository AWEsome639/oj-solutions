#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    // group assignment for numbers 1 to 12 (1-based index)
    // group 0: 1,3,5,7,8,10,12 (months with 31 days)
    // group 1: 4,6,9,11 (months with 30 days)
    // group 2: 2 (February)
    int group[13] = {0, 0, 2, 0, 1, 0, 1, 0, 0, 1, 0, 1, 0};
    int x, y;
    cin >> x >> y;
    if (group[x] == group[y]) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    return 0;
}
