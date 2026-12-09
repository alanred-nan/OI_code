#include <bits/stdc++.h>
using namespace std;
struct node{
    int fail,vis[27],end;
}triee[100007];
int tot=0;//分配编号
void insert(string s){
    int now=0,l=s.size();
    for(int i=0;i<l;i++){
        if(triee[now].vis[s[i]-'0'+1]==0){
            triee[now].vis[s[i]-'0'+1]=++cnt;
        }
        now=triee[now].vis[s[n]]
    }
}
int main(){
    int n;

}