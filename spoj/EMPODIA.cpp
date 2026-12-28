#include <bits/stdc++.h>
using namespace std;
int main(){
    int t; if(scanf("%d",&t)!=1) return 0;
    vector<int> a, nsv, nlv, emp, head, nxt, st;
    while(t--){
        int M; scanf("%d",&M);
        a.resize(M);
        for(int i=0;i<M;i++) scanf("%d",&a[i]);
        nsv.assign(M,M);
        st.clear(); st.reserve(M);
        for(int i=0;i<M;i++){
            while(!st.empty() && a[i] < a[st.back()]){ nsv[st.back()]=i; st.pop_back(); }
            st.push_back(i);
        }
        nlv.assign(M,-1);
        st.clear();
        for(int i=M-1;i>=0;i--){
            while(!st.empty() && a[i] > a[st.back()]){ nlv[st.back()]=i; st.pop_back(); }
            st.push_back(i);
        }
        head.assign(2*M+1,-1);
        nxt.assign(M,-1);
        emp.assign(M,-1);
        int num=0, latest=-1;
        for(int i=0;i<M;i++){
            int j=a[i]-i+M;
            for(int k=head[j]; k!=-1; k=nxt[k]){
                int prev=k;
                if(prev<=latest) break;
                if(nlv[i]>=prev) break;
                if(nsv[prev]>i){
                    emp[prev]=i;
                    if(prev>latest) latest=prev;
                    num++;
                }
            }
            nxt[i]=head[j]; head[j]=i;
        }
        printf("%d\n", num);
        for(int i=0;i<M;i++) if(emp[i]>=0) printf("%d %d\n", i+1, emp[i]+1);
    }
    return 0;
}
