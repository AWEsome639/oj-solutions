#include <bits/stdc++.h>
using namespace std;
int main(){
    string s;
    while(cin >> s){
        bool hasUnder=false, hasUpper=false;
        for(char ch: s){
            if(ch=='_') hasUnder=true;
            if(ch>='A' && ch<='Z') hasUpper=true;
        }
        bool err=false;
        if(hasUnder){
            if(hasUpper) err=true;
            if(s.empty() || s.front()=='_' || s.back()=='_') err=true;
            for(size_t i=0;i+1<s.size();i++) if(s[i]=='_' && s[i+1]=='_') err=true;
            for(char ch: s){
                if(!((ch>='a'&&ch<='z')||ch=='_')) err=true;
            }
            if(!err){
                string out;
                bool upNext=false;
                for(char ch: s){
                    if(ch=='_'){ upNext=true; }
                    else {
                        if(upNext){ out += (char)toupper((unsigned char)ch); upNext=false; }
                        else out += ch;
                    }
                }
                cout << out << '\n';
            }
        } else {
            if(s.empty() || !(s[0]>='a' && s[0]<='z')) err=true;
            for(char ch: s){
                if(!((ch>='a'&&ch<='z')||(ch>='A'&&ch<='Z'))) err=true;
            }
            if(!err){
                string out;
                for(char ch: s){
                    if(ch>='A' && ch<='Z'){ out += '_'; out += (char)tolower((unsigned char)ch); }
                    else out += ch;
                }
                cout << out << '\n';
            }
        }
        if(err) cout << "Error!\n";
    }
    return 0;
}
