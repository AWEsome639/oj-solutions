#include <cstdio>
#include <string>
#include <vector>
#include <queue>
#include <unordered_map>
using namespace std;
int main(){
    char buf[32];
    if(scanf("%s",buf)!=1)return 0;
    string s=buf;
    int m; if(scanf("%d",&m)!=1)return 0;
    vector<int> qs(m);
    for(int i=0;i<m;i++){ if(scanf("%d",&qs[i])!=1) return 0; }
    auto toInt=[&](const string& t)->int{
        long long v=0;
        for(char c:t) v=v*10+(c-'0');
        return (int)v;
    };
    unordered_map<int,int> dist;
    dist.reserve(200000);
    queue<string> q;
    dist[toInt(s)]=0; q.push(s);
    while(!q.empty()){
        string cur=q.front(); q.pop();
        int cd=dist[toInt(cur)];
        int L=cur.size();
        vector<string> nxt;
        // 1) 交换任意两位
        for(int i=0;i<L;i++)for(int j=i+1;j<L;j++){
            string t=cur; swap(t[i],t[j]); nxt.push_back(t);
        }
        // 2) 删除一位
        if(L>1) for(int i=0;i<L;i++){ string t=cur; t.erase(t.begin()+i); nxt.push_back(t); }
        // 3) 相邻两位之间插入 x，要求 s_i < x < s_{i+1}
        for(int i=0;i+1<L;i++){
            int a=cur[i]-'0', b=cur[i+1]-'0';
            for(int x=a+1;x<b;x++){
                string t=cur;
                t.insert(t.begin()+i+1, char('0'+x));
                nxt.push_back(t);
            }
        }
        for(auto&t:nxt){
            int v=toInt(t);
            if(dist.count(v)) continue;
            dist[v]=cd+1;
            q.push(t);
        }
    }
    for(int i=0;i<m;i++){
        auto it=dist.find(qs[i]);
        printf("%d\n", it==dist.end()? -1 : it->second);
    }
    return 0;
}
