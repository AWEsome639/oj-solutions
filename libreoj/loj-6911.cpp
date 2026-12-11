#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    if (!getline(cin, s)) return 0;
    const string pre = "You are right, but ";
    if (s.size() >= pre.size() && s.compare(0, pre.size(), pre) == 0) cout << "AI\n";
    else cout << "Human\n";
    return 0;
}
