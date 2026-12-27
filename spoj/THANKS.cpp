#include <bits/stdc++.h>
// THANKS - Thank you messages
// Input: T G (your gender), then T lines: name Si and Gi (sender gender)
// Output: For each, "Welcome Si, ;)" if Gi != G, else "Welcome Si"
using namespace std;

int main() {
    int T, G;
    cin >> T >> G;
    for (int i = 0; i < T; ++i) {
        string name;
        int Gi;
        cin >> name >> Gi;
        cout << "Welcome " << name;
        if (Gi != G) {
            cout << ", ;)";
        }
        cout << '\n';
    }
    return 0;
}
