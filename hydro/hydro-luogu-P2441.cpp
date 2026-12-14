#include <bits/stdc++.h>
using namespace std;

static long long gcd_ll(long long a, long long b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return a;
}

static int gcd_int(int a, int b) {
    while (b) {
        int t = a % b;
        a = b;
        b = t;
    }
    return a;
}

static long long mod_pow(long long a, long long e, long long mod) {
    long long r = 1 % mod;
    while (e > 0) {
        if (e & 1LL) r = (r * a) % mod;
        a = (a * a) % mod;
        e >>= 1;
    }
    return r;
}

static bool is_prime(long long n) {
    if (n < 2) return false;
    static const int small[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    for (int i = 0; i < 12; ++i) {
        int p = small[i];
        if (n % p == 0) return n == p;
    }
    long long d = n - 1;
    int s = 0;
    while ((d & 1LL) == 0) {
        d >>= 1;
        ++s;
    }
    static const int bases[3] = {2, 7, 61};
    for (int i = 0; i < 3; ++i) {
        long long a = bases[i];
        if (a >= n) continue;
        long long x = mod_pow(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int r = 1; r < s; ++r) {
            x = (x * x) % n;
            if (x == n - 1) {
                composite = false;
                break;
            }
        }
        if (composite) return false;
    }
    return true;
}

static long long pollard_rho(long long n) {
    if ((n & 1LL) == 0) return 2;
    if (n % 3 == 0) return 3;
    long long c = 1;
    while (true) {
        long long x = 2, y = 2, d = 1;
        while (d == 1) {
            x = (x * x + c) % n;
            y = (y * y + c) % n;
            y = (y * y + c) % n;
            long long diff = x - y;
            if (diff < 0) diff = -diff;
            d = gcd_ll(diff, n);
        }
        if (d != n) return d;
        ++c;
    }
}

static void factor_rec(long long n, vector<int>& res) {
    if (n == 1) return;
    if (is_prime(n)) {
        res.push_back((int)n);
        return;
    }
    long long d = pollard_rho(n);
    factor_rec(d, res);
    factor_rec(n / d, res);
}

static vector<int> factorize_distinct(int x) {
    vector<int> res;
    if (x <= 1) return res;
    static const int small[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    for (int i = 0; i < 12; ++i) {
        int p = small[i];
        if (x % p == 0) {
            res.push_back(p);
            while (x % p == 0) x /= p;
        }
    }
    if (x > 1) factor_rec(x, res);
    sort(res.begin(), res.end());
    res.erase(unique(res.begin(), res.end()), res.end());
    return res;
}

struct Query {
    int type;
    int u;
    int val;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    if (!(cin >> n >> k)) return 0;

    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    vector<vector<int> > children(n + 1);
    vector<int> indeg(n + 1, 0);
    for (int i = 1; i < n; ++i) {
        int x, y;
        cin >> x >> y;
        children[x].push_back(y);
        ++indeg[y];
    }

    int root = 1;
    for (int i = 1; i <= n; ++i) {
        if (indeg[i] == 0) {
            root = i;
            break;
        }
    }

    vector<Query> qs(k);
    vector<vector<int> > queriesAt(n + 1);
    vector<int> queryVal(k, 0);
    vector<char> dirty(n + 1, 0);
    vector<int> running(a);

    for (int i = 0; i < k; ++i) {
        int t;
        cin >> t;
        if (t == 1) {
            int u;
            cin >> u;
            qs[i].type = 1;
            qs[i].u = u;
            qs[i].val = 0;
            queriesAt[u].push_back(i);
            queryVal[i] = running[u];
        } else {
            int u, v;
            cin >> u >> v;
            qs[i].type = 2;
            qs[i].u = u;
            qs[i].val = v;
            dirty[u] = 1;
            running[u] = v;
        }
    }

    unordered_map<int, int> facMap;
    facMap.max_load_factor(0.7f);
    facMap.reserve((size_t)(n + 10) * 2);
    vector<vector<int> > facPool;

    auto getFac = [&](int x) -> int {
        unordered_map<int, int>::iterator it = facMap.find(x);
        if (it != facMap.end()) return it->second;
        int id = (int)facPool.size();
        facPool.push_back(factorize_distinct(x));
        facMap[x] = id;
        return id;
    };

    vector<int> nodeFacId(n + 1, -1);
    for (int u = 1; u <= n; ++u) nodeFacId[u] = getFac(a[u]);

    vector<int> queryFacId(k, -1);
    for (int i = 0; i < k; ++i) {
        if (qs[i].type == 1) queryFacId[i] = getFac(queryVal[i]);
    }

    // Compress all used prime factors to dense ids.
    vector<int> allPrimes;
    allPrimes.reserve((size_t)n * 4 + 100);
    for (size_t i = 0; i < facPool.size(); ++i) {
        for (size_t j = 0; j < facPool[i].size(); ++j) {
            allPrimes.push_back(facPool[i][j]);
        }
    }
    sort(allPrimes.begin(), allPrimes.end());
    allPrimes.erase(unique(allPrimes.begin(), allPrimes.end()), allPrimes.end());

    for (size_t i = 0; i < facPool.size(); ++i) {
        for (size_t j = 0; j < facPool[i].size(); ++j) {
            int raw = facPool[i][j];
            int id = (int)(lower_bound(allPrimes.begin(), allPrimes.end(), raw) - allPrimes.begin());
            facPool[i][j] = id;
        }
    }
    int primeCount = (int)allPrimes.size();
    vector<int>().swap(allPrimes);

    // Iterative DFS: depth, tin, tout.
    vector<int> parent(n + 1, 0), depth(n + 1, 0), tin(n + 1, 0), tout(n + 1, 0);
    int timer = 0;
    vector<pair<int, int> > st;
    st.reserve((size_t)2 * n + 5);
    st.push_back(make_pair(root, 0));
    while (!st.empty()) {
        pair<int, int> cur = st.back();
        st.pop_back();
        int u = cur.first;
        if (cur.second == 0) {
            tin[u] = ++timer;
            st.push_back(make_pair(u, 1));
            for (int i = (int)children[u].size() - 1; i >= 0; --i) {
                int v = children[u][i];
                parent[v] = u;
                depth[v] = depth[u] + 1;
                st.push_back(make_pair(v, 0));
            }
        } else {
            tout[u] = timer;
        }
    }

    // Nearest non-dirty ancestor sharing a prime factor.
    vector<int> baseAns(k, -1);
    vector<int> last(primeCount, 0);
    vector<pair<int, int> > changes;
    changes.reserve((size_t)n * 10 + 10);
    vector<pair<int, int> > st2;
    st2.reserve((size_t)2 * n + 5);
    st2.push_back(make_pair(root, 0));

    while (!st2.empty()) {
        pair<int, int> cur = st2.back();
        st2.pop_back();
        int u = cur.first;

        if (cur.second == 0) {
            for (size_t qi = 0; qi < queriesAt[u].size(); ++qi) {
                int qid = queriesAt[u][qi];
                const vector<int>& f = facPool[queryFacId[qid]];
                int best = -1;
                for (size_t j = 0; j < f.size(); ++j) {
                    int p = f[j];
                    int v = last[p];
                    if (v != 0) {
                        if (best == -1 || depth[v] > depth[best]) best = v;
                    }
                }
                baseAns[qid] = best;
            }

            if (!dirty[u]) {
                const vector<int>& f = facPool[nodeFacId[u]];
                for (size_t j = 0; j < f.size(); ++j) {
                    int p = f[j];
                    int old = last[p];
                    changes.push_back(make_pair(p, old));
                    last[p] = u;
                }
            }

            st2.push_back(make_pair(u, 1));
            for (int i = (int)children[u].size() - 1; i >= 0; --i) {
                st2.push_back(make_pair(children[u][i], 0));
            }
        } else {
            if (!dirty[u]) {
                const vector<int>& f = facPool[nodeFacId[u]];
                for (size_t j = 0; j < f.size(); ++j) {
                    pair<int, int> ch = changes.back();
                    changes.pop_back();
                    last[ch.first] = ch.second;
                }
            }
        }
    }

    vector<int> dirtyList;
    for (int u = 1; u <= n; ++u) {
        if (dirty[u]) dirtyList.push_back(u);
    }

    vector<int> cur(a);
    string out;
    out.reserve((size_t)k * 8);

    for (int i = 0; i < k; ++i) {
        if (qs[i].type == 1) {
            int u = qs[i].u;
            int best = baseAns[i];
            int vu = cur[u];

            for (size_t j = 0; j < dirtyList.size(); ++j) {
                int v = dirtyList[j];
                if (v == u) continue;
                if (tin[v] <= tin[u] && tin[u] <= tout[v]) {
                    if (gcd_int(cur[v], vu) > 1) {
                        if (best == -1 || depth[v] > depth[best]) best = v;
                    }
                }
            }

            out += to_string(best);
            out.push_back('\n');
        } else {
            cur[qs[i].u] = qs[i].val;
        }
    }

    cout << out;
    return 0;
}
