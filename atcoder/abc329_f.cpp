#include <bits/stdc++.h>
using namespace std;
int main() {
    int N, Q; scanf("%d %d", &N, &Q);
    vector<set<int>*> box(N);
    for (int i = 0; i < N; i++) { int c; scanf("%d", &c); box[i] = new set<int>(); box[i]->insert(c); }
    while (Q--) {
        int a, b; scanf("%d %d", &a, &b); --a; --b;
        if (a != b) {
            if (box[a]->size() > box[b]->size()) { set<int>* tmp = box[a]; box[a] = box[b]; box[b] = tmp; }
            for (int c : *box[a]) box[b]->insert(c);
            box[a]->clear();
        }
        printf("%d\n", (int)box[b]->size());
    }
    return 0;
}
