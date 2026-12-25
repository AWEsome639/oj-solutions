#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    // R: current rating, G: desired rating
    int R, G;
    cin >> R >> G;
    // The new rating is (R + x) / 2 = G
    // So, R + x = 2 * G => x = 2 * G - R
    int performance = 2 * G - R;
    cout << performance << endl;
    return 0;
}
