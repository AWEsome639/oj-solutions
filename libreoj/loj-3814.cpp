#include <bits/stdc++.h>
using namespace std;

string s;
int p;

struct Node { int a, b, k; };

Node parse() {
    if (s[p] == '?') {
        p++;
        return {1, 1, 1};
    }
    bool isMax = (s[p + 1] == 'a'); // 'max' has 'a', 'min' has 'i'
    p += 3;
    // now s[p] == '('
    p++;
    Node A = parse();
    while (s[p] != ',') p++;
    p++;
    Node B = parse();
    while (s[p] != ')') p++;
    p++;
    Node res;
    res.k = A.k + B.k;
    if (isMax) {
        res.a = A.a + B.a;
        res.b = max(A.b + B.k, B.b + A.k);
    } else {
        res.a = min(A.a, B.a);
        res.b = A.b + B.b - 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    getline(cin, s);
    p = 0;
    Node root = parse();
    cout << root.b - root.a + 1 << "\n";
    return 0;
}
// Time: O(N), Memory: O(N)
