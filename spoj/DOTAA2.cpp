#include <bits/stdc++.h>
// DOTAA2 - DotA heroes ranking
// Sort by: higher accuracy (a), then higher speed (v), then lower stupidity (s), then name lex

using namespace std;

struct Hero {
    string name;
    int a, v, s;
};

int main() {
    int n;
    scanf("%d", &n);
    vector<Hero> heroes(n);
    for (int i = 0; i < n; ++i) {
        char buf[20];
        int a, v, s;
        scanf("%s %d %d %d", buf, &a, &v, &s);
        heroes[i] = {string(buf), a, v, s};
    }
    sort(heroes.begin(), heroes.end(), [](const Hero& h1, const Hero& h2) {
        if (h1.a != h2.a) return h1.a > h2.a;
        if (h1.v != h2.v) return h1.v > h2.v;
        if (h1.s != h2.s) return h1.s < h2.s;
        return h1.name < h2.name;
    });
    for (const auto& h : heroes) {
        printf("%s\n", h.name.c_str());
    }
    return 0;
}
