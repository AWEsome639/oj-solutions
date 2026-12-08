#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    int md[13]={0,31,29,31,30,31,30,31,31,30,31,30,31};
    vector<int> d;
    for(int i=0;i<N;i++){
        int m,day;scanf("%d%d",&m,&day);
        int s=0; for(int j=1;j<m;j++)s+=md[j]; s+=day; d.push_back(s);
    }
    sort(d.begin(),d.end());
    int best=0;
    if(N==0) best=366;
    else {
        for(int i=0;i<N;i++){
            int nxt=(i+1<N)?d[i+1]:d[0]+366;
            best=max(best,nxt-d[i]-1);
        }
    }
    long long num=86400LL*best;
    long long ans=(num+183)/366;
    printf("%lld\n",ans);
    return 0;
}
