#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;
const int MAXN = 40;

// Precompute factorials and modular inverses
long long fact[MAXN + 1], invFact[MAXN + 1];

long long modExp(long long base, long long exp, long long mod) {
    long long result = 1;
    while (exp > 0) {
        if (exp % 2 == 1) result = (result * base) % mod;
        base = (base * base) % mod;
        exp /= 2;
    }
    return result;
}

void precomputeFactorials() {
    fact[0] = 1;
    for (int i = 1; i <= MAXN; ++i) {
        fact[i] = (fact[i - 1] * i) % MOD;
    }
    for (int i = 0; i <= MAXN; ++i) {
        invFact[i] = modExp(fact[i], MOD - 2, MOD);
    }
}

// Find connected components using DFS
void dfs(int node, vector<vector<int>>& adj, vector<bool>& visited, vector<int>& component) {
    visited[node] = true;
    component.push_back(node);
    for (int neighbor : adj[node]) {
        if (!visited[neighbor]) {
            dfs(neighbor, adj, visited, component);
        }
    }
}

// Solve for one test case
long long solve(int N, vector<vector<int>>& adj) {
    vector<bool> visited(N + 1, false);
    vector<int> componentSizes;

    // Find all connected components
    for (int i = 1; i <= N; ++i) {
        if (!visited[i]) {
            vector<int> component;
            dfs(i, adj, visited, component);
            componentSizes.push_back(component.size());
        }
    }

    // Inclusion-Exclusion over connected components
    vector<long long> f(N + 1, 0);
    f[0] = 1; // Base case: 0 blocks

    for (int c : componentSizes) {
        vector<long long> newF(N + 1, 0);
        for (int b = 1; b <= c; ++b) {
            long long sign = (b % 2 == c % 2) ? 1 : -1;
            long long comb = fact[c - 1] * invFact[b - 1] % MOD * invFact[c - b] % MOD;
            long long term = (sign * comb % MOD * fact[c] % MOD * invFact[b] % MOD) % MOD;
            if (term < 0) term += MOD;

            for (int B = b; B <= N; ++B) {
                newF[B] = (newF[B] + f[B - b] * term % MOD) % MOD;
            }
        }
        f = newF;
    }

    // Calculate BAD permutations
    long long bad = 0;
    for (int B = 1; B <= N; ++B) {
        bad = (bad + f[B] * fact[B] % MOD) % MOD;
    }

    // Calculate GOOD permutations
    long long good = (fact[N] - bad + MOD) % MOD;
    return good;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    precomputeFactorials();

    int T;
    cin >> T;
    for (int t = 1; t <= T; ++t) {
        int N, M;
        cin >> N >> M;

        vector<vector<int>> adj(N + 1);
        for (int i = 0; i < M; ++i) {
            int A, B;
            cin >> A >> B;
            adj[A].push_back(B);
            adj[B].push_back(A);
        }

        long long result = solve(N, adj);
        cout << "Case #" << t << ": " << result << "\n";
    }

    return 0;
}
