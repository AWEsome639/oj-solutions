#include <bits/stdc++.h>
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    std::vector<int> H(N);
    for(int i=0;i<N;i++) scanf("%d",&H[i]);
    std::vector<int> st; st.reserve(N);
    for(int i=0;i<N;i++){
        long long pops=0;
        while(!st.empty() && st.back()<H[i]){ pops++; st.pop_back(); }
        long long c = pops + (long long)st.size();
        printf("%lld\n",c);
        st.push_back(H[i]);
    }
    return 0;
}
