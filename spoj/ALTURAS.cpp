#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    vector<int> women, men;
    int x;

    // Read women's heights
    while (cin >> x && x != 0) {
        women.push_back(x);
    }

    // Read men's heights
    while (cin >> x && x != 0) {
        men.push_back(x);
    }

    // Merge both lists
    vector<int> all;
    all.insert(all.end(), women.begin(), women.end());
    all.insert(all.end(), men.begin(), men.end());

    // Sort and remove duplicates
    sort(all.begin(), all.end());
    all.erase(unique(all.begin(), all.end()), all.end());

    // Output merged unique sorted list
    for (size_t i = 0; i < all.size(); ++i) {
        if (i) cout << " ";
        cout << all[i];
    }
    cout << endl;

    // Output number of women
    cout << women.size() << endl;
    // Output number of men
    cout << men.size() << endl;
    // Output number of different heights
    cout << all.size() << endl;

    return 0;
}
