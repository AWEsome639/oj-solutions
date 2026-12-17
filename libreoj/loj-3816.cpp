// CEOI 2022 Drawing
// Rooted "two anchored points on the hull" recursive construction along heavy
// paths (global balanced binary tree trick).  Root vertex u is placed at the
// leftmost point; the heavy-path leaf v is placed at the last point in polar
// order around ans[u]; the path midpoint md splits the remaining points by
// polar angle around ans[md] into the blue/green/yellow subproblems.
// Complexity O(N log^2 N) (each level sorts the subproblem's points).
// The dfs is iterative (a path-shaped tree would overflow the stack).
#include <iostream>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
#define mems(x, v) memset(x, v, sizeof x)
#define mcpy(x, y) memcpy(x, y, sizeof x)
using namespace std;
typedef pair <int, int> pii;
typedef long long ll;
typedef unsigned long long ull;
typedef long double wisdom;

const int N = 2e5 + 5;
struct Edge {int now, nxt;} e[N << 1]; int head[N], cur;
void add(int u, int v) {e[++cur].now = v, e[cur].nxt = head[u], head[u] = cur;}
struct Node {int x, y, id;} a[N], ans[N], temp[N]; int siz[N], son[N], fat[N], X[N];
void dfs(int u, int fa) {
	static vector<int> order, stk;
	order.clear(); stk.clear();
	fat[u] = fa; stk.push_back(u);
	while (!stk.empty()) {
		int x = stk.back(); stk.pop_back();
		order.push_back(x);
		for (int i = head[x], v; i; i = e[i].nxt) if ((v = e[i].now) != fat[x] && !ans[v].id) {fat[v] = x; stk.push_back(v);}
	}
	for (size_t i = 0; i < order.size(); i++) siz[order[i]] = 1, son[order[i]] = -1;
	for (int i = (int)order.size() - 1; i > 0; i--) {
		int x = order[i], p = fat[x];
		siz[p] += siz[x];
		if (!~son[p] || siz[x] > siz[son[p]]) son[p] = x;
	}
}

Node rt;
bool operator < (Node p, Node q) {return 1ll * (q.y - rt.y) * (p.x - rt.x) > 1ll * (p.y - rt.y) * (q.x - rt.x);}
void solve(int u, int v, int l, int r) { //(u,v] chain solve [l,r]
	if (l > r) return; rt = ans[u];
	{
		Node R = rt;
		sort(a + l, a + r + 1, [R](const Node &p, const Node &q) { return 1LL * (q.y - R.y) * (p.x - R.x) > 1LL * (p.y - R.y) * (q.x - R.x); });
	}
	if (u == v) {
		dfs(u, 0); while (~son[v]) v = son[v];
		ans[v] = a[r--]; if (l > r) return;
	}
	if (fat[v] == u) return solve(u, u, l, r);
	int md = v; while (fat[md] != u && 2 * siz[md] < siz[u] + siz[v]) md = fat[md];

	int p = l + (siz[u] - siz[md]) - 1;
	rt = ans[v];
	{
		Node R = rt;
		int mi = p;
		for (int i = p + 1; i <= r; i++) { Node &x = a[i]; Node &y = a[mi]; if (1LL * (y.y - R.y) * (x.x - R.x) > 1LL * (x.y - R.y) * (y.x - R.x)) mi = i; }
		swap(a[l], a[mi]);
	}
	ans[md] = a[l];
	rt = ans[md]; int cur = l;
	{
		static vector<Node> tmp;
		tmp.clear(); tmp.reserve(r - l);
		for (int i = l + 1; i <= r; i++) if (ans[u] < a[i]) tmp.push_back(a[i]);
		int cntTrue = (int)tmp.size();
		for (int i = l + 1; i <= r; i++) if (!(ans[u] < a[i])) tmp.push_back(a[i]);
		for (int i = l + 1; i <= r; i++) a[i] = tmp[i - l - 1];
		cur = l + cntTrue;
	}
	{
		Node R = rt;
		auto cmp = [R](const Node &p, const Node &q) { return 1LL * (q.y - R.y) * (p.x - R.x) > 1LL * (p.y - R.y) * (q.x - R.x); };
		sort(a + l + 1, a + cur + 1, cmp);
		sort(a + cur + 1, a + r + 1, cmp);
	}
	solve(u, md, l + 1, p), solve(md, v, p + 1, r);
}
int main() {
	//freopen("draw.in", "r", stdin); freopen("draw.out", "w", stdout);
	int n; scanf("%d", &n);
	for (int i = 1, u, v; i < n; i++) scanf("%d%d", &u, &v), add(u, v), add(v, u);
	for (int i = 1; i <= n; i++) scanf("%d%d", &a[i].x, &a[i].y), a[i].id = i;
	int p = -1; for (int i = 1; i <= n; i++) if (!~p || a[i].x < a[p].x || (a[i].x == a[p].x && a[i].y < a[p].y)) p = i;
	swap(a[1], a[p]), ans[1] = a[1]; solve(1, 1, 2, n);
	for (int i = 1; i <= n; i++) X[ans[i].id] = i;
	for (int i = 1; i <= n; i++) printf("%d ", X[i]);
	return 0;
}