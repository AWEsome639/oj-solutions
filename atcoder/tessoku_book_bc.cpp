#include <cstdio>
#include <set>
int main(){int q;scanf("%d",&q);std::set<long long> st;for(int i=0;i<q;i++){int t;long long x;scanf("%d %lld",&t,&x);if(t==1)st.insert(x);else if(t==2)st.erase(x);else{std::set<long long>::iterator it=st.lower_bound(x);printf("%lld\n",it==st.end()?-1:*it);}}return 0;}
