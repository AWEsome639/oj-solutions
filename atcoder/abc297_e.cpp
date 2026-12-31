#include <cstdio>
#include <set>
#include <queue>
#include <vector>
using namespace std;
int main(){
    int n,k; scanf("%d %d",&n,&k);
    vector<long long> a(n);
    for(int i=0;i<n;i++) scanf("%lld",&a[i]);
    set<long long> seen; priority_queue<long long, vector<long long>, greater<long long>> pq;
    for(int i=0;i<n;i++){ if(seen.insert(a[i]).second) pq.push(a[i]); }
    long long cur=0;
    for(int t=0;t<k;t++){
        cur=pq.top(); pq.pop();
        for(int i=0;i<n;i++){
            long long nx=cur+a[i];
            if(seen.insert(nx).second) pq.push(nx);
        }
    }
    printf("%lld\n",cur);
    return 0;
}
