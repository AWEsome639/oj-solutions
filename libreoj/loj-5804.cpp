#include "magiccity.h"
#include <cstdio>
#include <cstring>
#include <utility>
#include <vector>
using namespace std;

// On LOJ, magiccity.h provides main() and grades via function call:
// define construct(K) returning (T, E).
pair<vector<int>, vector<pair<int, int> > > construct(int K) {
    vector<int> T;
    vector<pair<int, int> > E;

    if (K == 1) {
        T.push_back(0);
        T.push_back(1);
        E.push_back(make_pair(0, 1));
    } else if (K == 2) {
        int vid[4][4];
        memset(vid, -1, sizeof(vid));
        for (int t = 0; t < 4; ++t) {
            for (int a = 0; a < 4; ++a) {
                if (a == t) continue;
                vid[t][a] = (int)T.size();
                T.push_back(t);
            }
        }
        for (int a = 0; a < 4; ++a) {
            vector<int> others;
            for (int t = 0; t < 4; ++t) if (t != a) others.push_back(t);
            for (int i = 0; i < (int)others.size(); ++i) {
                for (int j = i + 1; j < (int)others.size(); ++j) {
                    int u = vid[others[i]][a];
                    int v = vid[others[j]][a];
                    E.push_back(make_pair(u, v));
                }
            }
        }
    } else if (K <= 5) {
        int n = 2 * K;
        vector<vector<int> > blocks;
        if (K == 3) {
            blocks = {{0, 1, 3}, {0, 2, 4}, {1, 2, 3}, {1, 3, 4}};
        } else if (K == 4) {
            blocks = {{0, 1, 2, 3}, {0, 1, 2, 4}, {0, 1, 5, 6}, {2, 4, 5, 6}, {3, 4, 5, 6}};
        } else {
            blocks = {{0, 1, 2, 3, 4}, {0, 1, 2, 4, 5}, {0, 1, 6, 7, 8}, {2, 4, 6, 7, 8}, {3, 5, 6, 7, 8}};
        }
        int b = (int)blocks.size();
        vector<vector<int> > nb(n, vector<int>(b));
        for (int t = 0; t < n; ++t) {
            for (int j = 0; j < b; ++j) {
                nb[t][j] = 0;
                for (size_t q = 0; q < blocks[j].size(); ++q) {
                    int x = (t + 1 + blocks[j][q]) % n;
                    nb[t][j] |= (1 << x);
                }
            }
        }
        vector<vector<int> > id(n, vector<int>(b));
        for (int t = 0; t < n; ++t) {
            for (int j = 0; j < b; ++j) {
                id[t][j] = (int)T.size();
                T.push_back(t);
            }
        }
        for (int t = 0; t < n; ++t) {
            for (int x = t + 1; x < n; ++x) {
                vector<int> L1, L2;
                for (int j = 0; j < b; ++j) if (nb[t][j] & (1 << x)) L1.push_back(j);
                for (int j = 0; j < b; ++j) if (nb[x][j] & (1 << t)) L2.push_back(j);
                for (size_t q = 0; q < L1.size() && q < L2.size(); ++q) {
                    E.push_back(make_pair(id[t][L1[q]], id[x][L2[q]]));
                }
            }
        }
    } else {
        int n = 2 * K;
        const int B = 6;
        static const int pats[4][3] = {
            {0, 2, 4}, {0, 3, 5}, {1, 2, 5}, {1, 3, 4}
        };
        T.reserve(n * B);
        for (int t = 0; t < n; ++t)
            for (int s = 0; s < B; ++s)
                T.push_back(t);
        int m = n - 1;
        E.reserve(3 * K * (2 * K - 1));
        for (int r = 0; r < m; ++r) {
            int col = r % 4;
            vector<pair<int, int> > pairs;
            pairs.push_back(make_pair(n - 1, r));
            for (int i = 1; i < K; ++i) {
                int a = (r + i) % m;
                int b = (r - i % m + m) % m;
                pairs.push_back(make_pair(a, b));
            }
            for (size_t q = 0; q < pairs.size(); ++q) {
                int x = pairs[q].first;
                int y = pairs[q].second;
                for (int z = 0; z < 3; ++z) {
                    int s = pats[col][z];
                    int u = x * B + s;
                    int v = y * B + s;
                    if (u > v) swap(u, v);
                    E.push_back(make_pair(u, v));
                }
            }
        }
    }

    return make_pair(T, E);
}
