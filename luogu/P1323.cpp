#include <cstdio>
#include <queue>
#include <set>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
int main(){
    int k,m;
    if(scanf("%d %d",&k,&m)!=2)return 0;
    // 第一部分：用小顶堆生成前 k 小的集合元素
    priority_queue<ll, vector<ll>, greater<ll>> pq;
    set<ll> seen;
    pq.push(1); seen.insert(1);
    vector<ll> vals;
    while((int)vals.size()<k){
        ll x=pq.top(); pq.pop();
        vals.push_back(x);
        if(vals.size()>=k) break;
        ll a=2*x+1, b=4*x+5;
        if(!seen.count(a)){ seen.insert(a); pq.push(a); }
        if(!seen.count(b)){ seen.insert(b); pq.push(b); }
    }
    string s;
    for(ll v:vals) s+=to_string(v);
    printf("%s\n", s.c_str());
    // 第二部分：删除 m 个数字使剩下最大 —— 单调栈（遇到更大的弹出前面的）
    string st;
    int kk=m;
    for(char c:s){
        while(kk>0 && !st.empty() && st.back()<c){ st.pop_back(); kk--; }
        st.push_back(c);
    }
    while(kk>0 && !st.empty()){ st.pop_back(); kk--; }
    printf("%s\n", st.c_str());
    return 0;
}
