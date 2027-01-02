// DIFFV - Different Vectors
// Two vectors are equivalent iff one is a cyclic shift of the other after
// applying an arbitrary bijection on the values (which only preserves the
// "equal-position relation"). Normalize each vector to its lexicographically
// smallest first-occurrence labeling over all cyclic shifts, then count
// distinct fingerprints.

#include <cstdio>
#include <vector>
#include <set>
using namespace std;

static void label(const vector<int>& a, int start, int k, vector<int>& out) {
    vector<int> seenVal;
    vector<int> seenId;
    int nextId = 0;
    for (int i = 0; i < k; ++i) {
        int v = a[(start + i) % k];
        int id = -1;
        for (int j = 0; j < (int)seenVal.size(); ++j) {
            if (seenVal[j] == v) { id = seenId[j]; break; }
        }
        if (id < 0) {
            id = nextId++;
            seenVal.push_back(v);
            seenId.push_back(id);
        }
        out[i] = id;
    }
}

static vector<int> fingerprint(const vector<int>& a, int k) {
    vector<int> best(k, k);
    vector<int> cur(k);
    for (int s = 0; s < k; ++s) {
        label(a, s, k, cur);
        if (cur < best) best = cur;
    }
    return best;
}

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int N, K;
        scanf("%d %d", &N, &K);
        set<vector<int>> groups;
        for (int i = 0; i < N; ++i) {
            vector<int> a(K);
            for (int j = 0; j < K; ++j) scanf("%d", &a[j]);
            groups.insert(fingerprint(a, K));
        }
        printf("%d\n", (int)groups.size());
    }
    return 0;
}
