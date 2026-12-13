#include <bits/stdc++.h>
using namespace std;
int main(){
    int n;
    scanf("%d",&n);
    vector<int> id(n+1), ty(n+1);
    vector<pair<int,int>> ord(n);
    for(int i=1;i<=n;i++){
        char buf[32];
        scanf("%s",buf);
        char c=buf[0];
        int v=atoi(buf+1);
        id[i]=v;
        ty[i]=(c=='s')?1:-1;
        ord[i-1]=make_pair(v,i);
    }
    sort(ord.begin(),ord.end());
    vector<long long> diff(n+2,0);
    int p=0;
    while(p<n){
        int q=p;
        while(q<n && ord[q].first==ord[p].first) q++;
        vector<int> pos, sg;
        for(int t=p;t<q;t++){
            int i=ord[t].second;
            pos.push_back(i);
            sg.push_back(ty[i]);
        }
        int L=(int)pos.size();
        int bal=0, mn=0;
        vector<int> P(L+1);
        P[0]=0;
        for(int t=0;t<L;t++){ bal+=sg[t]; P[t+1]=bal; if(P[t+1]<mn) mn=P[t+1]; }
        if(bal!=0){ p=q; continue; }
        for(int t=0;t<L;t++){
            if(P[t]!=mn) continue;
            if(t==0){
                if(pos[L-1]+1<=n){ diff[pos[L-1]+1]++; diff[n+1]--; }
                diff[1]++; diff[pos[0]+1]--;
            }else{
                diff[pos[t-1]+1]++; diff[pos[t]+1]--;
            }
        }
        p=q;
    }
    long long cur=0, best=-1;
    int bestp=1;
    for(int i=1;i<=n;i++){
        cur+=diff[i];
        if(cur>best){ best=cur; bestp=i; }
    }
    printf("%d %lld\n",bestp,best);
    return 0;
}
// Time: O(n log n), Memory: O(n)
