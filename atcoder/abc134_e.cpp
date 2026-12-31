#include <bits/stdc++.h>
using namespace std;
int main(){
    int n; if(scanf("%d",&n)!=1) return 0;
    multiset<int> st;
    for(int i=0;i<n;i++){
        int a;scanf("%d",&a);
        auto it=st.lower_bound(a);
        if(it==st.begin()) st.insert(a);
        else { --it; st.erase(it); st.insert(a); }
    }
    printf("%d\n",(int)st.size());
    return 0;
}
