#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 998244353;

int main(){
    int m; string s;
    if(!(cin>>m)) return 0;
    cin>>s;
    int n = (int)s.size();
    // KMP failure
    vector<int> fail(n+1,0);
    for(int i=1;i<n;i++){
        int k=fail[i];
        while(k && s[i]!=s[k]) k=fail[k];
        if(s[i]==s[k]) k++;
        fail[i+1]=k;
    }
    // Mc[l] = max{ s[j] : j in fail-chain(l), j <= n-1 }
    vector<char> Mc(n+1,'a');
    for(int l=0;l<=n;l++){
        char best='a';
        if(l<=n-1) best=max(best,s[l]);
        if(l>0) best=max(best,Mc[fail[l]]);
        Mc[l]=best;
    }
    // L = first state l>=1 (l<=n-1) with s[l] < Mc[fail[l]] ; states 0..L reachable
    int L=n;
    for(int l=1;l<=n-1;l++) if(s[l] < Mc[fail[l]]){ L=l; break; }
    int S = L+1; // states 0..L
    // transitions of KMP automaton
    auto go = [&](int l, char c)->int{
        int j=l;
        if(j==n) j=fail[n];
        while(j>0 && s[j]!=c) j=fail[j];
        if(s[j]==c) j++;
        return j;
    };
    // rows: drop entries (target<=l) ; climb target l+1
    vector<vector<pair<int,int>>> drop(S);
    vector<int> diag(S,0);
    vector<int> climb(S,0);
    for(int l=0;l<S;l++){
        char lim=Mc[l];
        vector<int> cnt(S+2,0);
        for(char c='a';c<='z';c++){
            if(c<lim) continue;
            int t;
            if(l<n && c==s[l]) t=l+1;      // climb (only possible if Mc[l]==s[l])
            else t=go(l,c);
            if(t==l){ diag[l]++; continue; }
            if(l<n && c==s[l]){ climb[l]=1; continue; }
            if(t<=l) cnt[t]++;
            else { /* should not happen */ }
        }
        for(int t=0;t<=l;t++) if(cnt[t]) drop[l].push_back({t,cnt[t]});
    }
    // char poly: D_0=1 ; D_k=(x-a_kk)D_{k-1} - sum_{i<=k-2} A[k-1][i] D_i
    vector<vector<long long>> P(S+1);
    P[0] = {1};
    for(int k=1;k<=S;k++){
        int st=k-1;
        vector<long long> cur(k+1,0);
        long long dg=diag[st];
        for(int j=0;j<k;j++){
            long long v=P[st][j];
            cur[j] = (cur[j] - dg*v) % MOD;
            cur[j+1] = (cur[j+1] + v) % MOD;
        }
        for(auto &e: drop[st]){
            int t=e.first; long long w=e.second;
            if(t>k-2) continue;
            for(int j=0;j<=t;j++) cur[j] = (cur[j] - w*P[t][j]) % MOD;
        }
        for(auto &x: cur) x=(x%MOD+MOD)%MOD;
        P[k]=cur;
    }
    // c_i = coeff of x^{S-i}
    vector<long long> c(S+1,0);
    for(int i=1;i<=S;i++) c[i]=P[S][S-i];
    // Newton: p_0=S
    vector<long long> p(m+1,0);
    p[0]=S%MOD;
    for(int k=1;k<=m;k++){
        long long acc=0;
        int up=min(k-1,S);
        for(int i=1;i<=up;i++) acc=(acc + c[i]*p[k-i])%MOD;
        if(k<=S) acc=(acc + (long long)k%MOD*c[k])%MOD;
        p[k]=((-acc)%MOD+MOD)%MOD;
    }
    long long tot=1;
    for(int i=0;i<m;i++) tot=tot*26%MOD;
    long long ans=((tot-p[m])%MOD+MOD)%MOD;
    cout<<ans<<"\n";
    return 0;
}
