#include <bits/stdc++.h>
using namespace std;

int main() {
    int a, b, c;
    cin >> a >> b >> c;

    // Use a set to store unique colors
    set<int> colors;
    colors.insert(a);
    colors.insert(b);
    colors.insert(c);

    // Output the size of the set, which is the number of unique colors
    cout << colors.size() << endl;

    return 0;
}
