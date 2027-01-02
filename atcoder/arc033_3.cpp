#include <bits/stdc++.h>
using namespace std;
int bit[200005]; int sz=200002;
void add(int i,int v){ for(;i<=sz;i+=i&-i) bit[i]+=v; }
int sum_(int i){ int s=0; for(;i>0;i-=i&-i) s+=bit[i]; return s; }
int kth(int k){ int lo=1, hi=sz, ans=sz; while(lo<=hi){ int mid=(lo+hi)/2; if(sum_(mid)>=k){ ans=mid; hi=mid-1; } else lo=mid+1; } return ans; }
int main(){
    int Q; if(scanf("%d",&Q)!=1) return 0;
    vector<int> out;
    for(int i=0;i<Q;i++){
        int t,x; scanf("%d %d",&t,&x);
        if(t==1) add(x,1);
        else { int v=kth(x); add(v,-1); out.push_back(v); }
    }
    for(int v:out) printf("%d\n",v);
    return 0;
}
