#include <cstdio>
#include <vector>
#include <set>
using namespace std;
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int n, m, k; scanf("%d %d %d",&n,&m,&k);
        vector<int> c(n);
        for(int i=0;i<n;++i) scanf("%d",&c[i]);
        vector<int> nxt(n, n), seen(m+1, n);
        for(int i=n-1;i>=0;--i){ nxt[i] = seen[c[i]]; seen[c[i]] = i; }
        /* resident flavours keyed by their next-use position, farthest first */
        set<pair<int,int>, greater<pair<int,int> > > far;
        vector<int> pos(m+1, -1);
        long long clean = 0;
        for(int i=0;i<n;++i){
            int f = c[i], nt = nxt[i];
            if(pos[f] != -1){
                far.erase(make_pair(pos[f], f));
                far.insert(make_pair(nt, f));
                pos[f] = nt;
            } else {
                ++clean;
                if((int)far.size() == k){
                    pair<int,int> victim = *far.begin();
                    far.erase(far.begin());
                    pos[victim.second] = -1;
                }
                far.insert(make_pair(nt, f));
                pos[f] = nt;
            }
        }
        printf("%lld\n", clean);
    }
    return 0;
}
