#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    vector<vector<long long>> rows(7);
    for(int i=0;i<n;i++){
        int p; long long t;
        if(scanf("%d %lld",&p,&t)!=2) return 0;
        if(p<1) p=1; if(p>6) p=6;
        rows[p].push_back(t);
    }
    int ans=0;
    for(int r=1;r<=6;r++){
        auto&v=rows[r];
        if(v.empty()) continue;
        sort(v.begin(), v.end());
        size_t i=0;
        while(i<v.size()){
            long long cover = v[i]+59;   // 在该时刻发坚果，可覆盖 [t, t+59]
            ans++;
            while(i<v.size() && v[i]<=cover) i++;
        }
    }
    printf("%d\n", ans);
    return 0;
}
