#include <cstdio>
#include <algorithm>
#include <map>
#include <vector>
using namespace std;

static const long long MOD = 1000000007LL;
static map<long long, long long> memo;

/* 必须把长度也编进 key：只用 key = key*29 + v[i] 时，前导零会与短向量碰撞
   —— [0,2,2,5,6] 与 [2,2,5,6] 得到同一个 key，于是 k=5 那次（sum 检查不通过、
   返回 0）把答案污染给了 k=4 那次。实测反例 3 3 3 6 9：正解 1，旧码 0。 */
static long long encode(const vector<int> &v) {
    long long key = (long long)v.size();
    for (size_t i = 0; i < v.size(); ++i) key = key * 29 + v[i];
    return key;
}

static long long solve(vector<int> need);

static long long enumerateTeam(vector<int> &need, int j, int points, int k, vector<int> &rest) {
    if (j == k) {
        if (points != need[0]) return 0;
        rest.clear();
        for (int i = 1; i < k; ++i) {
            if (need[i] < 0) return 0;
            rest.push_back(need[i]);
        }
        sort(rest.begin(), rest.end());
        return solve(rest);
    }
    if (points > need[0]) return 0;
    int leftGames = k - j;
    if (points + 3 * leftGames < need[0]) return 0;
    long long total = 0;
    int lim = 3 * (k - 2);
    // team 0 wins
    {
        int p = points + 3;
        if (p <= need[0]) total += enumerateTeam(need, j + 1, p, k, rest);
    }
    // draw
    {
        int p = points + 1;
        if (p <= need[0] && need[j] >= 1) {
            need[j] -= 1;
            if (need[j] <= lim) total += enumerateTeam(need, j + 1, p, k, rest);
            need[j] += 1;
        }
    }
    // team 0 loses
    {
        if (need[j] >= 3) {
            need[j] -= 3;
            if (need[j] <= lim) total += enumerateTeam(need, j + 1, points, k, rest);
            need[j] += 3;
        }
    }
    return total % MOD;
}

static long long solve(vector<int> need) {
    int k = (int)need.size();
    if (k <= 1) return (k == 0 || need[0] == 0) ? 1 : 0;
    long long key = encode(need);
    map<long long, long long>::iterator it = memo.find(key);
    if (it != memo.end()) return it->second;
    long long g = (long long)k * (k - 1) / 2;
    long long sum = 0;
    int maxp = 3 * (k - 1);
    for (int i = 0; i < k; ++i) {
        if (need[i] < 0 || need[i] > maxp) { memo[key] = 0; return 0; }
        sum += need[i];
    }
    if (sum < 2 * g || sum > 3 * g) { memo[key] = 0; return 0; }
    vector<int> rest;
    long long res = enumerateTeam(need, 1, 0, k, rest) % MOD;
    memo[key] = res;
    return res;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> need(n);
    for (int i = 0; i < n; ++i) scanf("%d", &need[i]);
    sort(need.begin(), need.end());
    printf("%lld\n", solve(need));
    return 0;
}
