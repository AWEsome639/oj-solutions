#include <cstdio>
#include <cstdlib>
#include <vector>
using namespace std;
int M;
vector<int> h;
vector<long long> d1, d0v;
inline void addRange(int l,int r,long long a,long long b){
    if(l>r) return;
    d1[l]+=a; d1[r+1]-=a;
    d0v[l]+=b; d0v[r+1]-=b;
}
int main(){
    if(scanf("%d",&M)!=1) return 0;
    h.assign(M+1,0);
    for(int i=1;i<=M;i++) scanf("%d",&h[i]);
    // build min-cartesian tree (leftmost min as ancestor): pop while h[top] > h[i]
    vector<int> left(M+1,0), right(M+1,0), par(M+1,0), st;
    st.reserve(M+1);
    for(int i=1;i<=M;i++){
        int last=0;
        while(!st.empty() && h[st.back()] > h[i]){ last=st.back(); st.pop_back(); }
        if(last){ left[i]=last; par[last]=i; }
        if(!st.empty()){ right[st.back()]=i; par[i]=st.back(); }
        st.push_back(i);
    }
    // subtree ranges via iterative dfs from root (node with par==0, the first pushed bottom)
    vector<int> Lr(M+1,0), Rr(M+1,0);
    // process nodes in reverse of stack order? do iterative post-order
    vector<int> order; order.reserve(M);
    // root: stack bottom = st[0]
    int root = st.empty()?1:st[0];
    vector<int> stack2; stack2.push_back(root);
    vector<int> trav; trav.reserve(M);
    while(!stack2.empty()){
        int u=stack2.back(); stack2.pop_back(); trav.push_back(u);
        if(left[u]) stack2.push_back(left[u]);
        if(right[u]) stack2.push_back(right[u]);
    }
    // compute ranges: propagate from root: L=parent bound
    Lr[root]=1; Rr[root]=M;
    for(size_t k=0;k<trav.size();k++){
        int u=trav[k];
        if(left[u]){ Lr[left[u]]=Lr[u]; Rr[left[u]]=u-1; }
        if(right[u]){ Lr[right[u]]=u+1; Rr[right[u]]=Rr[u]; }
    }
    d1.assign(M+2,0); d0v.assign(M+2,0);
    for(int p=1;p<=M;p++){
        int L=Lr[p], R=Rr[p]; long long v=h[p];
        // x in [L,p-1]: v*(x-L+1)*(R-p+1)
        addRange(L,p-1, v*(long long)(R-p+1), v*(long long)(R-p+1)*(1- (long long)L));
        // x = p
        addRange(p,p,0, v*(long long)(p-L+1)*(long long)(R-p+1));
        // x in [p+1,R]: v*(p-L+1)*(R-x+1)
        addRange(p+1,R, -(v*(long long)(p-L+1)), v*(long long)(p-L+1)*(long long)(R+1));
    }
    long long c1=0,c0=0;
    for(int x=1;x<=M;x++){
        c1+=d1[x]; c0+=d0v[x];
        long long ans=c1*(long long)x + c0;
        if(x>1) putchar(' ');
        printf("%lld",ans);
    }
    putchar('\n');
    return 0;
}
