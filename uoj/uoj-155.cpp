#include <cstdio>

namespace maze_io{

#ifdef WIN32

#define LLD "%I64d"

#else

#define LLD "%lld"

#endif

typedef long long lld;
const int BUFF_MAGIC = (1 << 30) - 1;
int n, m, k, t;
int ans_buff = 0;
	
void get_args(int* n, int* m, int* k, int* t){
	scanf("%d%d%d%d", n, m, k, t);
	maze_io::n = *n;
	maze_io::m = *m;
	maze_io::k = *k;
	maze_io::t = *t;
}

void get_line(int* p, int* u, int* v, long long* w){
	int x, y;
	scanf("%d%d%d" LLD "%d%d", p, u, v, w, &x, &y);
	*u = (*u + (x & ans_buff) - 1) % n + 1;
	*v = (*v + (y & ans_buff) - 1) % n + 1;
}

void put_ans(int ans){
	printf("%d\n", ans);
	ans_buff = ((ans_buff << 1) | ans) & BUFF_MAGIC;
}

#ifdef LLD

#undef LLD

#endif

}

/* ---------- solution ---------- */

static const int MAXN155 = 100005;
static int fa[MAXN155];
static int rk155[MAXN155];
static long long pot155[MAXN155];   /* pot[x] = weight(root -> x) */
static long long cyc155[MAXN155];   /* gcd of closed-walk weights of the component (root only), 0 = acyclic */

static long long gcdll155(long long a, long long b){
	if(a < 0) a = -a;
	if(b < 0) b = -b;
	while(b){ long long r = a % b; a = b; b = r; }
	return a;
}

static int find155(int x){
	if(fa[x] == x) return x;
	int p = fa[x];
	int r = find155(p);
	pot155[x] += pot155[p];
	fa[x] = r;
	return r;
}

int main(){
	int n155, m155, k155, t155;
	maze_io::get_args(&n155, &m155, &k155, &t155);
	(void)k155; (void)t155;

	for(int i = 1; i <= n155; i++){
		fa[i] = i;
		rk155[i] = 1;
		pot155[i] = 0;
		cyc155[i] = 0;
	}

	for(int i = 0; i < m155; i++){
		int p, u, v;
		long long w;
		maze_io::get_line(&p, &u, &v, &w);
		int ru = find155(u), rv = find155(v);
		if(p == 0){
			/* add edge: weight(u -> v) = w */
			if(ru == rv){
				long long c = w - (pot155[v] - pot155[u]);
				cyc155[ru] = gcdll155(cyc155[ru], c);
			}else{
				long long x = pot155[v] - pot155[u] - w;  /* weight(rv -> ru) */
				if(rk155[ru] < rk155[rv]){
					fa[ru] = rv;
					pot155[ru] = x;
					cyc155[rv] = gcdll155(cyc155[rv], cyc155[ru]);
					if(rk155[ru] == rk155[rv]) rk155[rv]++;
				}else{
					fa[rv] = ru;
					pot155[rv] = -x;
					cyc155[ru] = gcdll155(cyc155[ru], cyc155[rv]);
					if(rk155[ru] == rk155[rv]) rk155[ru]++;
				}
			}
		}else{
			int ans;
			if(ru != rv){
				ans = 0;
			}else{
				long long diff = w - (pot155[v] - pot155[u]);
				if(cyc155[ru] == 0) ans = (diff == 0) ? 1 : 0;
				else ans = (diff % cyc155[ru] == 0) ? 1 : 0;
			}
			maze_io::put_ans(ans);
		}
	}
	return 0;
}
