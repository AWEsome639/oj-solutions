#include <bits/stdc++.h>
using namespace std;
int main(){
    int n;
    if(scanf("%d",&n)!=1) return 0;
    unordered_map<string,int> symId;
    symId.reserve(20000);
    vector<string> disName(n);
    vector<vector<int> > dis(n);
    char buf[64];
    for(int i=0;i<n;i++){
        if(scanf("%63s",buf)!=1) return 0;
        disName[i]=buf;
        int k; scanf("%d",&k);
        dis[i].reserve(k);
        for(int j=0;j<k;j++){
            scanf("%63s",buf);
            auto it=symId.find(string(buf));
            int id;
            if(it==symId.end()){ id=(int)symId.size(); symId[string(buf)]=id; }
            else id=it->second;
            dis[i].push_back(id);
        }
    }
    int t; scanf("%d",&t);
    int S=(int)symId.size()+2;
    vector<int> mark(S,0);
    int stamp=0;
    vector<int> qids;
    for(int c=1;c<=t;c++){
        int q; scanf("%d",&q);
        stamp++;
        qids.clear();
        for(int j=0;j<q;j++){
            scanf("%63s",buf);
            auto it=symId.find(string(buf));
            if(it!=symId.end() && mark[it->second]!=stamp){ mark[it->second]=stamp; qids.push_back(it->second); }
        }
        int best=-1; vector<int> win;
        for(int i=0;i<n;i++){
            int cnt=0;
            const vector<int>& v=dis[i];
            for(size_t j=0;j<v.size();j++) if(mark[v[j]]==stamp) cnt++;
            if(cnt>best){ best=cnt; win.clear(); win.push_back(i); }
            else if(cnt==best) win.push_back(i);
        }
        printf("Diagnosis #%d:\n",c);
        for(size_t i=0;i<win.size();i++) printf("%s\n",disName[win[i]].c_str());
    }
    return 0;
}
