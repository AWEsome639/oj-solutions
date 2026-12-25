#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    int H, W;
    cin >> H >> W;
    vector<string> img(H);
    for (int i = 0; i < H; ++i) {
        cin >> img[i];
    }
    string border(W + 2, '#');
    cout << border << '\n';
    for (int i = 0; i < H; ++i) {
        cout << '#' << img[i] << '#' << '\n';
    }
    cout << border << '\n';
    return 0;
}
