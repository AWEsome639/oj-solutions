#include <cstdio>
#include <cstdlib>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;
static const int BUFSZ=1<<22;
static char buf[BUFSZ]; static int blen=0, bpos=0;
static inline int gc(){
    if(bpos>=blen){ blen=(int)fread(buf,1,BUFSZ,stdin); bpos=0; if(blen<=0) return -1; }
    return buf[bpos++];
}
static inline bool readInt(long long &x){
    int c=gc(); while(c!=-1 && (c<'0'||c>'9') && c!='-') c=gc();
    if(c==-1) return false;
    bool neg=false; if(c=='-'){ neg=true; c=gc(); }
    long long v=0; while(c>='0'&&c<='9'){ v=v*10+(c-'0'); c=gc(); }
    x = neg? -v : v; return true;
}
int main(){
    long long T; if(!readInt(T)) return 0;
    vector<vector<int>> adj;
    unordered_map<long long,int> mult;
    vector<int> deg;
    for(long long tc=1; tc<=T; tc++){
        long long N,M; readInt(N); readInt(M);
        int n=(int)N;
        adj.assign(n+1, {});
        mult.clear(); mult.reserve((size_t)M*2+16);
        for(long long i=0;i<M;i++){
            long long a,b; readInt(a); readInt(b);
            if(a>b) swap(a,b);
            long long key=a*(N+1)+b;
            auto it=mult.find(key);
            if(it==mult.end()){ mult[key]=1; adj[(size_t)a].push_back((int)b); adj[(size_t)b].push_back((int)a); }
            else it->second++;
        }
        printf("Case #%lld:\n", tc);
        long long Q; readInt(Q);
        unordered_map<long long, pair<long long,long long>> cache;
        for(long long qi=0; qi<Q; qi++){
            long long a,b; readInt(a); readInt(b);
            long long lo=a<b?a:b, hi=a<b?b:a;
            long long key=lo*(N+1)+hi;
            if(lo==hi){ printf("0 1\n"); continue; }
            auto cit=cache.find(key);
            if(cit!=cache.end()){
                if(cit->second.first<0) printf("The pair of cities are not connected or too far away.\n");
                else printf("%lld %lld\n", cit->second.first, cit->second.second);
                continue;
            }
            long long dist=-1, cnt=0;
            auto dit=mult.find(key);
            if(dit!=mult.end()){ dist=1; cnt=dit->second; }
            else {
                const vector<int> &A = adj[(size_t)lo], &B = adj[(size_t)hi];
                const vector<int> &small = (A.size()<=B.size())? A : B;
                int other = (A.size()<=B.size())? (int)hi : (int)lo;
                for(size_t i=0;i<small.size();i++){
                    int u=small[i];
                    if(u==other) continue;
                    long long kk1 = (long long)lo*(N+1)+u;
                    if(lo>u) kk1=(long long)u*(N+1)+lo;
                    auto m1=mult.find(kk1); if(m1==mult.end()) continue;
                    long long kk2=(long long)hi*(N+1)+u;
                    if(hi>u) kk2=(long long)u*(N+1)+hi;
                    auto m2=mult.find(kk2); if(m2==mult.end()) continue;
                    if(dist<0){ dist=2; }
                    cnt += (long long)m1->second * m2->second;
                }
            }
            cache[key]=make_pair(dist,cnt);
            if(dist<0) printf("The pair of cities are not connected or too far away.\n");
            else printf("%lld %lld\n", dist, cnt);
        }
    }
    return 0;
}
