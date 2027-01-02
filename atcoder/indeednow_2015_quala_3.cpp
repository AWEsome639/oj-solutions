#include <cstdio>
#include <vector>
#include <algorithm>
#include <functional>
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    std::vector<int> s(N); for(int i=0;i<N;i++) scanf("%d",&s[i]);
    std::sort(s.begin(), s.end(), std::greater<int>());
    std::vector<int> pos;
    for(int i=0;i<N;i++) if(s[i]>0) pos.push_back(s[i]);
    int m=(int)pos.size();
    int Q; if(scanf("%d",&Q)!=1) return 0;
    for(int q=0;q<Q;q++){
        int k; scanf("%d",&k);
        int ans;
        if(k>=m) ans=0;
        else ans=pos[k]+1;
        printf("%d\n",ans);
    }
    return 0;
}
