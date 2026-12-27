#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    string line;
    while(getline(cin,line)){
        if(!line.empty() && line.back()=='\r') line.pop_back();
        if(line.empty()) continue;
        int n = atoi(line.c_str());
        string needle, hay;
        if(!getline(cin,needle)) break;
        if(!getline(cin,hay)) break;
        if(!needle.empty() && needle.back()=='\r') needle.pop_back();
        if(!hay.empty() && hay.back()=='\r') hay.pop_back();
        if((int)needle.size()!=n) n=(int)needle.size();
        vector<int> pi(n,0);
        for(int i=1;i<n;i++){
            int j=pi[i-1];
            while(j>0 && needle[i]!=needle[j]) j=pi[j-1];
            if(needle[i]==needle[j]) j++;
            pi[i]=j;
        }
        int j=0;
        string out;
        for(int i=0;i<(int)hay.size();i++){
            while(j>0 && hay[i]!=needle[j]) j=pi[j-1];
            if(hay[i]==needle[j]) j++;
            if(j==n){
                out += to_string(i-n+1);
                out += '\n';
                j=pi[j-1];
            }
        }
        out += '\n';
        cout << out;
    }
    return 0;
}
