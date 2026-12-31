#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    int n; scanf("%d",&n);
    vector<int> a(n+1);
    for(int i=1;i<=n;i++) scanf("%d",&a[i]);
    vector<int> pos[11];
    long long ans=0; int M=0;
    for(int r=1;r<=n;r++){
        int z=a[r];
        for(int y=1;y<=10;y++){
            int x=2*y-z;
            if(x<1||x>10) continue;
            auto it=upper_bound(pos[y].begin(),pos[y].end(),r-1);
            if(it==pos[y].begin()) continue;
            int j=*(it-1);
            auto it2=upper_bound(pos[x].begin(),pos[x].end(),j-1);
            if(it2==pos[x].begin()) continue;
            int i=*(it2-1);
            if(i>M) M=i;
        }
        ans+=M;
        pos[z].push_back(r);
    }
    printf("%lld\n",ans);
    return 0;
}
