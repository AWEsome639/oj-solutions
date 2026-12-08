// UOJ #588 【ZJOI2020】抽卡
// 模型: E[min_S T_S] = sum_{J nonempty} (-1)^{|J|+1} E[T_{U(J)}], E[T_U] = n*H_{|U|}
// 每个极大连续段内窗口等长 ==> 集合 J 的并大小 = k + sum min(相邻起点的间隔, k)
// 段内多项式 P(x) = sum_J (-1)^{|J|} x^{|U(J)|}; F = prod P;  answer = -n * sum_s F_s H_s
// 复杂度 O(sum L^2 + n^2)  (仅部分分规模, 见 md)
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int MOD = 998244353;


static void trim(vector<int> &v){ while(!v.empty() && v.back()==0) v.pop_back(); }

// out += a (no shift)
static void addTo(vector<int> &out, const vector<int> &a, int sign){
    if((int)out.size() < (int)a.size()) out.resize(a.size(), 0);
    if(sign>0){ for(size_t i=0;i<a.size();++i){ int t = out[i] + a[i]; if(t>=MOD) t-=MOD; out[i]=t; } }
    else { for(size_t i=0;i<a.size();++i){ int t = out[i] - a[i]; if(t<0) t+=MOD; out[i]=t; } }
}

int main(){
    int m, k;
    if(scanf("%d %d", &m, &k) != 2) return 0;
    vector<int> a(m);
    int n = 0;
    for(int i=0;i<m;i++){ if(scanf("%d", &a[i]) != 1){ fprintf(stderr,"bad input\n"); abort(); } n = max(n, a[i]); }
    if(m > 6000){ fprintf(stderr, "uoj-588: m=%d exceeds partial-support limit (need O(n log^2 n) segment NTT)\n", m); abort(); }
    sort(a.begin(), a.end());
    vector<int> runs;
    for(int i=0;i<m;){
        int j=i; while(j+1<m && a[j+1]==a[j]+1) j++;
        runs.push_back(j-i+1); i=j+1;
    }
    vector<int> inv(m+2,0);
    inv[1]=1; for(int i=2;i<=m+1;i++) inv[i] = (int)((ll)(MOD - MOD/i) * inv[MOD%i] % MOD);
    vector<int> H(m+2,0);
    for(int i=1;i<=m+1;i++){ H[i] = H[i-1] + inv[i]; if(H[i]>=MOD) H[i]-=MOD; }

    vector<int> F(1,1);
    for(int L : runs){
        if(L < k) continue;
        int W = L - k + 1;
        vector<vector<int>> A(W+1);
        vector<int> U(1,0), V(1,0), S(1,0);
        for(int j=1;j<=W;j++){
            // U_j = x*A_{j-1} + x*U_{j-1} - x^k*A_{j-k}
            vector<int> nU;
            size_t need = 1;
            if(j-1>=1) need = max(need, A[j-1].size()+1);
            need = max(need, U.size()+1);
            if(j-k>=1) need = max(need, A[j-k].size()+ (size_t)k);
            nU.assign(need, 0);
            if(j-1>=1) for(size_t d=0;d<A[j-1].size();++d){ int t=nU[d+1]+A[j-1][d]; if(t>=MOD)t-=MOD; nU[d+1]=t; }
            for(size_t d=0;d<U.size();++d){ int t=nU[d+1]+U[d]; if(t>=MOD)t-=MOD; nU[d+1]=t; }
            if(j-k>=1) for(size_t d=0;d<A[j-k].size();++d){ int t=nU[d+k]-A[j-k][d]; if(t<0)t+=MOD; nU[d+k]=t; }
            U.swap(nU); trim(U);
            // A_j = -x^k - U - x^k * V   (V = S_{j-k-1})
            size_t deg = max((size_t)k, U.size());
            if(!V.empty()) deg = max(deg, V.size() + (size_t)k);
            vector<int> nA(deg, 0);
            for(size_t d=0;d<U.size();++d) nA[d] = (int)((MOD - U[d]) % MOD);
            for(size_t d=0;d<V.size();++d){ int t = nA[d+k] - V[d]; if(t<0)t+=MOD; nA[d+k]=t; }
            if((int)nA.size() > k) nA[k] = (nA[k] + MOD - 1) % MOD;
            else { nA.resize(k+1,0); nA[k] = MOD-1; }
            trim(nA);
            A[j] = nA;
            addTo(S, A[j], +1);
            if(j-k+1>=1) addTo(V, A[j-k+1], +1);
        }
        // P = 1 + S_W
        vector<int> P(S.size()+1, 0);
        for(size_t d=0;d<S.size();++d) P[d] = S[d];
        P[0] += 1; if(P[0]>=MOD) P[0]-=MOD;
        // F *= P (naive)
        vector<int> NF((size_t)F.size() + P.size() - 1, 0);
        for(size_t i=0;i<F.size();++i) if(F[i]) for(size_t j2=0;j2<P.size();++j2)
            NF[i+j2] = (NF[i+j2] + (ll)F[i]*P[j2]) % MOD;
        trim(NF);
        F.swap(NF);
    }
    ll ans = 0;
    for(size_t s=0;s<F.size();++s) if(F[s]) ans = (ans + (ll)F[s] * H[s]) % MOD;
    ans = (MOD - ans) % MOD;
    ans = ans * m % MOD;
    printf("%lld\n", ans);
    return 0;
}
