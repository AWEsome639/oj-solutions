#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    int N;
    cin >> N;
    // Calculate tax-included price: floor(1.08 * N)
    int price = (N * 108) / 100;
    if (price < 206) {
        cout << "Yay!" << endl;
    } else if (price == 206) {
        cout << "so-so" << endl;
    } else {
        cout << ":(" << endl;
    }
    return 0;
}
