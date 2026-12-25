#include <bits/stdc++.h>
using namespace std;

int main() {
    // Read the input string S
    string S;
    cin >> S;

    // Base price of ramen
    int price = 700;

    // For each topping, if present ('o'), add 100 yen
    for (char c : S) {
        if (c == 'o') price += 100;
    }

    // Output the total price
    cout << price << endl;

    return 0;
}
