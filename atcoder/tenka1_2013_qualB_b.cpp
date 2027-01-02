#include <cstdio>
#include <vector>
using namespace std;
int main(){
    int Q; long long L;
    if(scanf("%d %lld",&Q,&L)!=2) return 0;
    vector<pair<long long,long long> > st;
    long long sz=0;
    char op[8];
    bool dead=false;
    for(int i=0;i<Q && !dead;i++){
        scanf("%s",op);
        if(op[0]=='P' && op[1]=='u'){
            long long n,m; scanf("%lld %lld",&n,&m);
            if(sz > L-n){ printf("FULL\n"); dead=true; break; }
            if(!st.empty() && st.back().first==m) st.back().second+=n;
            else st.push_back(make_pair(m,n));
            sz+=n;
        } else if(op[0]=='P'){
            long long n; scanf("%lld",&n);
            if(sz < n){ printf("EMPTY\n"); dead=true; break; }
            while(n>0){
                long long take = st.back().second<n? st.back().second : n;
                st.back().second-=take; sz-=take; n-=take;
                if(st.back().second==0) st.pop_back();
            }
        } else if(op[0]=='T'){
            if(sz==0){ printf("EMPTY\n"); dead=true; break; }
            printf("%lld\n", st.back().first);
        } else {
            printf("%lld\n", sz);
        }
    }
    if(!dead) printf("SAFE\n");
    return 0;
}
