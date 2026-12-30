#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    int n;
    if(scanf("%d",&n)!=1) return 0;
    vector<long long> a(n);
    for(int i=0;i<n;i++) scanf("%lld",&a[i]);
    int S=3*n;
    vector<long long> b(S);
    for(int j=0;j<S;j++) b[j]=a[j%n];
    vector<int> cur(S), nxt(S), tmp1(S), tmp2(S), cnt;
    {
        vector<long long> vals=b;
        sort(vals.begin(),vals.end());
        vals.erase(unique(vals.begin(),vals.end()),vals.end());
        for(int j=0;j<S;j++) cur[j]=(int)(lower_bound(vals.begin(),vals.end(),b[j])-vals.begin());
    }
    long long L=1;
    while(L<n){
        int lim=S-(int)(2*L);
        int maxr=0;
        for(int j=0;j<lim;j++) if(cur[j]>maxr) maxr=cur[j];
        int maxr2=0;
        for(int j=0;j<lim;j++) if(cur[j+(int)L]>maxr2) maxr2=cur[j+(int)L];
        // sort by second key
        cnt.assign(maxr2+2,0);
        for(int j=0;j<lim;j++) cnt[cur[j+(int)L]+1]++;
        for(int r=0;r<=maxr2;r++) cnt[r+1]+=cnt[r];
        for(int j=0;j<lim;j++) tmp1[cnt[cur[j+(int)L]]++]=j;
        // sort by first key (stable)
        cnt.assign(maxr+2,0);
        for(int k=0;k<lim;k++) cnt[cur[tmp1[k]]+1]++;
        for(int r=0;r<=maxr;r++) cnt[r+1]+=cnt[r];
        for(int k=0;k<lim;k++){ int j=tmp1[k]; tmp2[cnt[cur[j]]++]=j; }
        int r=0;
        nxt[tmp2[0]]=0;
        for(int k=1;k<lim;k++){
            int x=tmp2[k], y=tmp2[k-1];
            if(cur[x]!=cur[y] || cur[x+(int)L]!=cur[y+(int)L]) r++;
            nxt[x]=r;
        }
        for(int j=0;j<lim;j++) cur[j]=nxt[j];
        L*=2;
    }
    vector<int> idx(n);
    for(int i=0;i<n;i++) idx[i]=i;
    sort(idx.begin(),idx.end(),[&](int x,int y){ if(cur[x]!=cur[y]) return cur[x]<cur[y]; return x<y; });
    for(int i=0;i<n;i++) printf("%d\n", idx[i]+1);
    return 0;
}
