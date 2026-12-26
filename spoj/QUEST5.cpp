#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int n; scanf("%d",&n);
        vector<pair<int,int>> v(n);
        for(int i=0;i<n;i++){
            int a,b; scanf("%d %d",&a,&b);
            v[i]={b,a};
        }
        sort(v.begin(),v.end());
        int ans=0;
        long long last=-1;
        for(auto &p: v){
            int b=p.first, a=p.second;
            if((long long)a>last){
                last=b; ans++;
            }
        }
        printf("%d\n",ans);
    }
    return 0;
}
