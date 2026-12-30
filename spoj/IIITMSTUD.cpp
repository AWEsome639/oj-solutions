#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    int n; if(scanf("%d",&n)!=1) return 0;
    vector<int> a(n);
    for(int i=0;i<n;i++) scanf("%d",&a[i]);
    long long total=0; for(int i=0;i<n;i++) total+=a[i];
    vector<long long> pre(n); long long s=0;
    for(int i=0;i<n;i++){ s+=a[i]; pre[i]=s; }
    vector<pair<long long,long long>> out;
    for(int k=0;k<n;k++){
        long long x=pre[k];
        if(x==0 || total%x) continue;
        // greedy check groups in order
        long long acc=0; bool ok=true; long long cnt=0;
        for(int i=0;i<n && ok;i++){
            if(acc+a[i]>x){ ok=false; break; }
            acc+=a[i];
            if(acc==x){ acc=0; cnt++; }
        }
        if(ok && acc==0 && cnt==total/x) out.push_back({x,cnt});
    }
    for(size_t i=0;i<out.size();i++) printf("%lld %lld\n", out[i].first, out[i].second);
    return 0;
}
