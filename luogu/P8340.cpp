// P8340 [AHOI2022] 山河重整  —— ⚠️ 本题不是 easy 题（省选难度），此处只放 O(N^2) 精确解，仅供小 N 验证。
// 题意：统计 S ⊆ {1..N} 的个数，使 1..N 每个数都能表示成 S 的某个子集之和，答案对 M 取模。
// 判据（贪心可达区间）：把 S 升序排列，维护可达前缀 [0,R]；元素 v 可取当且仅当 v <= R+1（否则 R+1 永远补不上）。
// 于是 DP：dp[R]=当前可达 R 的方案数（R 上限截到 N），对每个 v：不选 dp[R]；选则 dp[min(N,R+v)] += dp[R]，要求 R >= v-1。
// 复杂度 O(N^2)，N=5e5 的正解需要 O(N sqrt N) 级别的分拆/生成函数技巧（本轮未实现）。
// 已验证：样例 4 1000000007⇒3、10 1000000007⇒180、1000 65472⇒2136 全部吻合；样例 100000 100⇒96 跑不动。
#include <cstdio>
#include <vector>
using namespace std;
int main(){
    int N; long long M;
    if(scanf("%d %lld",&N,&M)!=2) return 0;
    vector<long long> dp(N+1,0), nd(N+1,0);
    dp[0]=1%M;
    for(int v=1;v<=N;v++){
        for(int R=0;R<=N;R++) nd[R]=dp[R];          // 不选 v
        for(int R=v-1;R<=N;R++){                    // 选 v：需要 R >= v-1
            if(!dp[R]) continue;
            int t=R+v; if(t>N) t=N;
            nd[t]=(nd[t]+dp[R])%M;
        }
        dp.swap(nd);
    }
    printf("%lld\n", dp[N]%M);
    return 0;
}
