#include<bits/stdc++.h>
using namespace std;
int main(){
    vector<vector<int>> rows;
    string s;
    getline(cin,s);
    stringstream ss(s);
    int x;
    vector<int> first;
    while(ss>>x) first.push_back(x);
    rows.push_back(first);
    while(1){
        vector<int> &prev=rows.back(),diffs;
        for(int i=1;i<prev.size();++i)
            diffs.push_back(prev[i]-prev[i-1]);
        if(count(diffs.begin(),diffs.end(),0)==diffs.size()) break;
        rows.push_back(diffs);
    }
    for(int t=0;t<3;++t){
        for(int k=rows.size()-1;k>=0;--k){
            int add = rows[k].back();
            if(k+1<rows.size()) add += rows[k+1].back();
            rows[k].push_back(add);
        }
    }
    vector<int>& r0=rows[0];
    cout<<r0[r0.size()-3]<<" "<<r0[r0.size()-2]<<" "<<r0[r0.size()-1]<<endl;
}