#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

struct Card { int n; string s; };

int val(int n) {
    if (n == 10 || n == 11 || n == 12) return 0;
    return n;
}

int score(const Card& a, const Card& b, const Card& c) {
    int best = max(max(val(a.n), val(b.n)), val(c.n));
    if (a.s == b.s) best = max(best, 20 + val(a.n) + val(b.n));
    if (a.s == c.s) best = max(best, 20 + val(a.n) + val(c.n));
    if (b.s == c.s) best = max(best, 20 + val(b.n) + val(c.n));
    return best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> suits;
    suits.push_back("espada");
    suits.push_back("basto");
    suits.push_back("copa");
    suits.push_back("oro");
    vector<int> nums;
    nums.push_back(1);
    nums.push_back(2);
    nums.push_back(3);
    nums.push_back(4);
    nums.push_back(5);
    nums.push_back(6);
    nums.push_back(7);
    nums.push_back(10);
    nums.push_back(11);
    nums.push_back(12);

    int n1, n2, n3;
    string s1, s2, s3;
    while (cin >> n1 >> s1 >> n2 >> s2 >> n3 >> s3) {
        if (n1 == -1) break;
        Card h[3] = {{n1, s1}, {n2, s2}, {n3, s3}};
        int orig = score(h[0], h[1], h[2]);
        int best = orig;
        for (int i = 0; i < 3; i++) {
            Card k[2];
            int kk = 0;
            for (int j = 0; j < 3; j++) {
                if (j != i) k[kk++] = h[j];
            }
            for (size_t si = 0; si < suits.size(); si++) {
                for (size_t ni = 0; ni < nums.size(); ni++) {
                    Card c;
                    c.n = nums[ni];
                    c.s = suits[si];
                    if (c.n == k[0].n && c.s == k[0].s) continue;
                    if (c.n == k[1].n && c.s == k[1].s) continue;
                    int sc = score(k[0], k[1], c);
                    best = max(best, sc);
                }
            }
        }
        cout << best - orig << '\n';
    }
    return 0;
}
