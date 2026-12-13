#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    string line; getline(cin,line);
    int n=line.size(), i=0;
    unordered_map<string,int> id;
    vector<string> dict;
    vector<int> words;
    vector<char> after;
    vector<vector<int>> sent(1);
    while(i<n){
        int j=i;
        while(j<n && line[j]>='a' && line[j]<='z') j++;
        string w=line.substr(i,j-i);
        int wid;
        auto it=id.find(w);
        if(it==id.end()){wid=(int)dict.size(); id[w]=wid; dict.push_back(w);}
        else wid=it->second;
        sent.back().push_back(wid);
        words.push_back(wid);
        i=j;
        char d=' ';
        if(i<n && line[i]==','){d=','; i+=2;}
        else if(i<n && line[i]=='.'){d='.'; if(i+1<n) i+=2; else i++;}
        else i++;
        after.push_back(d);
        if(d=='.' && i<n) sent.push_back({});
    }
    int W=(int)dict.size();
    vector<vector<pair<int,int>>> occ(W);
    for(int s=0;s<(int)sent.size();s++)
        for(int p=0;p<(int)sent[s].size();p++)
            occ[sent[s][p]].push_back({s,p});
    vector<char> B(W,0), A(W,0), inq(W,0);
    for(int t=0;t<(int)words.size();t++){
        if(after[t]==',') A[words[t]]=1;
        if(t>0 && after[t-1]==',') B[words[t]]=1;
    }
    queue<int> q;
    for(int w=0;w<W;w++) if(B[w]||A[w]){inq[w]=1;q.push(w);}
    while(!q.empty()){
        int w=q.front(); q.pop(); inq[w]=0;
        for(auto &pr:occ[w]){
            int s=pr.first,p=pr.second;
            if(B[w] && p>0){
                int u=sent[s][p-1];
                if(!A[u]){A[u]=1; if(!inq[u]){inq[u]=1;q.push(u);}}
            }
            if(A[w] && p<(int)sent[s].size()-1){
                int u=sent[s][p+1];
                if(!B[u]){B[u]=1; if(!inq[u]){inq[u]=1;q.push(u);}}
            }
        }
    }
    string out;
    for(int s=0;s<(int)sent.size();s++){
        for(int p=0;p<(int)sent[s].size();p++){
            int w=sent[s][p];
            if(p>0) out += B[w]?", ":" ";
            out += dict[w];
        }
        out += ". ";
    }
    if(!out.empty() && out.back()==' ') out.pop_back();
    cout<<out<<"\n";
    return 0;
}
// Time: O(L), Memory: O(L)
