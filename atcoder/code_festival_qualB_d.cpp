#include <bits/stdc++.h>
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    std::vector<int> h(N);
    for(int i=0;i<N;i++) scanf("%d",&h[i]);
    std::vector<int> pg(N,-1), ng(N,N);
    std::vector<int> st; st.reserve(N);
    for(int i=0;i<N;i++){
        while(!st.empty() && h[st.back()]<=h[i]) st.pop_back();
        pg[i] = st.empty()? -1 : st.back();
        st.push_back(i);
    }
    st.clear();
    for(int i=N-1;i>=0;i--){
        while(!st.empty() && h[st.back()]<=h[i]) st.pop_back();
        ng[i] = st.empty()? N : st.back();
        st.push_back(i);
    }
    for(int i=0;i<N;i++) printf("%d\n", ng[i]-pg[i]-2);
    return 0;
}
