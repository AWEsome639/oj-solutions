
#include <bits/stdc++.h>
using namespace std;
int main(){
    int n,k; if(scanf("%d %d",&n,&k)!=2) return 0;
    vector<vector<int>> res(n, vector<int>(k));
    for(int i=0;i<n;i++) for(int j=0;j<k;j++) scanf("%d",&res[i][j]);
    unordered_map<int,pair<int,int>> cur; // id -> (best rank, contest)
    unordered_map<int,char> confirmed;
    string out; out.reserve(1<<20);
    for(int i=0;i<n;i++){
        for(int j=0;j<k;j++){
            int id=res[i][j];
            auto it=cur.find(id);
            if(it==cur.end()) cur.emplace(id, make_pair(j+1,i));
            else if(j+1 < it->second.first) it->second = make_pair(j+1,i);
        }
        vector<pair<pair<int,int>,int>> lst;
        lst.reserve(cur.size());
        for(auto &kv: cur) lst.push_back({kv.second, kv.first});
        sort(lst.begin(), lst.end());
        vector<int> newly;
        for(size_t p=0;p<lst.size();p++){
            long long rank = lst[p].first.first;
            int id = lst[p].second;
            long long conf = (long long)p + (long long)(n-1-i)*(rank-1);
            if(conf < (long long)k){
                if(!confirmed.count(id)){ confirmed[id]=1; newly.push_back(id); }
            }
        }
        sort(newly.begin(), newly.end());
        for(size_t q=0;q<newly.size();q++){
            if(q) out += ' ';
            out += to_string(newly[q]);
        }
        out += '\n';
    }
    fwrite(out.data(),1,out.size(),stdout);
    return 0;
}
