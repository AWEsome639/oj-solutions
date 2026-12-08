#include <cstdio>
#include <vector>
#include <algorithm>
#include <queue>
#include <set>
using namespace std;
typedef long long ll;
int main(){
    int n,m,k;
    if(scanf("%d %d %d",&n,&m,&k)!=3)return 0;
    vector<ll> cur;
    for(int i=0;i<n;i++){
        vector<ll> row(m);
        for(int j=0;j<m;j++){ if(scanf("%lld",&row[j])!=1) return 0; }
        sort(row.begin(), row.end());
        if(i==0){
            cur.assign(row.begin(), row.begin()+min(m,k));
            continue;
        }
        // 合并两个有序表的前 k 小和：
        // 用小根堆 (i,j) 表示 cur[i]+row[j]，限制只从 (0,0) 出发向右/向下扩展
        vector<ll> nxt;
        priority_queue<tuple<ll,int,int>, vector<tuple<ll,int,int>>, greater<>> pq;
        set<pair<int,int>> vis;
        pq.push({cur[0]+row[0],0,0}); vis.insert({0,0});
        int need=k;
        int cu=cur.size(), rw=row.size();
        while(need>0 && !pq.empty()){
            auto [s,i2,j2]=pq.top(); pq.pop();
            nxt.push_back(s); need--;
            if(i2+1<cu && !vis.count({i2+1,j2})){ vis.insert({i2+1,j2}); pq.push({cur[i2+1]+row[j2], i2+1, j2}); }
            if(j2+1<rw && !vis.count({i2,j2+1})){ vis.insert({i2,j2+1}); pq.push({cur[i2]+row[j2+1], i2, j2+1}); }
        }
        cur=nxt;
    }
    for(size_t i=0;i<cur.size();i++) printf("%lld%c", cur[i], i+1==cur.size()?'\n':' ');
    return 0;
}
