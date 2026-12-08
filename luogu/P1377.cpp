#include <cstdio>
#include <vector>
#include <set>
#include <queue>
using namespace std;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    vector<int> a(n);
    for(int i=0;i<n;i++){ if(scanf("%d",&a[i])!=1) return 0; }
    // 用 set 维护已插入键，插入 k 时父节点 = 前驱/后继中「插入时间更晚」的那个
    vector<vector<int>> ch(n+1);
    vector<int> tm(n+1, -1);
    set<int> st;
    int root=-1;
    for(int i=0;i<n;i++){
        int k=a[i];
        tm[k]=i;
        if(st.empty()){ root=k; st.insert(k); continue; }
        auto it=st.lower_bound(k);
        int pred=-1, succ=-1;
        if(it!=st.begin()){ auto p=it; --p; pred=*p; }
        if(it!=st.end()) succ=*it;
        int par;
        if(pred<0) par=succ;
        else if(succ<0) par=pred;
        else par = (tm[pred]>tm[succ])? pred : succ;
        ch[par].push_back(k);
        st.insert(k);
    }
    // 字典序最小 = 每次取「父已输出」的最小结点
    priority_queue<int, vector<int>, greater<int>> pq;
    pq.push(root);
    vector<int> out;
    while(!pq.empty()){
        int u=pq.top(); pq.pop();
        out.push_back(u);
        for(int v:ch[u]) pq.push(v);
    }
    for(size_t i=0;i<out.size();i++) printf("%d%c", out[i], i+1==out.size()?'\n':' ');
    return 0;
}
