#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;
const int CAP=250;
static int p_[101], par[101];
int find(int x){ while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; } return x; }
int main(){
    while(true){
        int M,D;
        if(scanf("%d %d",&M,&D)!=2) break;
        if(M==0) break;
        char name[64];
        int L[101];
        map<string,int> id;
        vector<string> nm(M);
        for(int i=0;i<M;i++){
            scanf("%s %d",name,&L[i]);
            nm[i]=name; id[nm[i]]=i;
        }
        vector<pair<int,int> > dep;
        for(int j=0;j<D;j++){
            char a[64],b[64];
            scanf("%s %s",a,b);
            int u=id[a], v=id[b];
            dep.push_back(make_pair(u,v));
        }
        for(int i=0;i<M;i++) par[i]=i;
        for(size_t k=0;k<dep.size();k++){
            int u=find(dep[k].first), v=find(dep[k].second);
            if(u!=v) par[u]=v;
        }
        vector<int> groups[101];
        for(int i=0;i<M;i++) groups[find(i)].push_back(i);
        // dp over capacity: best topics, then min weight
        const int NEG=-1000000;
        vector<int> dp(CAP+1,NEG), ndp(CAP+1,NEG);
        dp[0]=0;
        for(int r=0;r<M;r++){
            if(groups[r].empty()) continue;
            vector<int>& g=groups[r];
            int s=(int)g.size();
            int idx[25];
            for(int i=0;i<s;i++) idx[i]=g[i];
            // enumerate subsets
            vector<pair<int,int> > opts; // (weight, count)
            for(int mask=0;mask<(1<<s);mask++){
                bool ok=true;
                int w=0,cnt=0;
                for(size_t k=0;k<dep.size()&&ok;k++){
                    int a=dep[k].first, b=dep[k].second;
                    if(find(a)!=r) continue;
                    int ia=-1, ib=-1;
                    for(int i=0;i<s;i++){ if(idx[i]==a) ia=i; if(idx[i]==b) ib=i; }
                    if(ia<0||ib<0) continue;
                    if((mask>>ia&1) && !(mask>>ib&1)) ok=false;
                }
                if(!ok) continue;
                for(int i=0;i<s;i++) if(mask>>i&1){ w+=L[idx[i]]; cnt++; }
                if(w<=CAP) opts.push_back(make_pair(w,cnt));
            }
            sort(opts.begin(),opts.end());
            ndp.assign(CAP+1,NEG);
            for(int c=0;c<=CAP;c++){
                if(dp[c]==NEG) continue;
                for(size_t k=0;k<opts.size();k++){
                    int nc=c+opts[k].first;
                    if(nc>CAP) break;
                    int val=dp[c]+opts[k].second;
                    if(val>ndp[nc]) ndp[nc]=val;
                }
            }
            dp.swap(ndp);
        }
        int best=-1, bw=0;
        for(int c=0;c<=CAP;c++) if(dp[c]>best){ best=dp[c]; bw=c; }
        printf("%d %d\n",best,CAP-bw);
    }
    return 0;
}
