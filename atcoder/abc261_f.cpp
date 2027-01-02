#include <bits/stdc++.h>
using namespace std;
/* inversions (strict >) inside seq, with local coordinate compression */
static long long invCount(const vector<int>& seq){
    if(seq.size()<2) return 0;
    vector<int> v(seq);
    sort(v.begin(),v.end());
    v.erase(unique(v.begin(),v.end()),v.end());
    int m=(int)v.size();
    vector<int> b(m+1,0);
    long long c=0;
    for(size_t k=0;k<seq.size();k++){
        int r=(int)(lower_bound(v.begin(),v.end(),seq[k])-v.begin())+1;
        int s=0;
        for(int i=r;i>0;i-=i&(-i)) s+=b[i];
        c += (long long)k - s;
        for(int i=r;i<=m;i+=i&(-i)) b[i]++;
    }
    return c;
}
int main(){
    int n; scanf("%d",&n);
    vector<int> C(n),X(n);
    for(int i=0;i<n;i++) scanf("%d",&C[i]);
    for(int i=0;i<n;i++) scanf("%d",&X[i]);
    long long total=invCount(X);
    vector<vector<int>> byColor(n+1);
    for(int i=0;i<n;i++) byColor[C[i]].push_back(X[i]);
    long long same=0;
    for(int c=1;c<=n;c++) if(byColor[c].size()>1) same += invCount(byColor[c]);
    printf("%lld\n", total-same);
    return 0;
}
