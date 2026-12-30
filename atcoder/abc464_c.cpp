#include <cstdio>
#include <vector>
using namespace std;
int main(){
    int n,m; if(scanf("%d %d",&n,&m)!=2) return 0;
    vector<vector<pair<int,int>>> ev(m+2);
    vector<int> cnt(n+1,0);
    for(int i=0;i<n;i++){
        int a,d,b; scanf("%d %d %d",&a,&d,&b);
        cnt[a]++;
        if(d<=m) ev[d].push_back(make_pair(a,b));
    }
    int distinct=0;
    for(int c=1;c<=n;c++) if(cnt[c]>0) distinct++;
    for(int d=1;d<=m;d++){
        for(size_t k=0;k<ev[d].size();k++){
            int a=ev[d][k].first, b=ev[d][k].second;
            cnt[a]--; if(cnt[a]==0) distinct--;
            if(cnt[b]==0) distinct++;
            cnt[b]++;
        }
        printf("%d\n", distinct);
    }
    return 0;
}
