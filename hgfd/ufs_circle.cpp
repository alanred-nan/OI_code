#include <bits/stdc++.h>
using namespace std;
int fa[1000007],dis[1000007],ans=1e9;
int find(int x){
    if(fa[x]!=x){
        int tmp=fa[x];
        fa[x]=find(fa[x]);
        dis[x]+=dis[tmp];
    }
    return fa[x];
}
void unite(int x,int y){
    int tx=find(x);
    int ty=find(y);
    if(tx!=ty){
        fa[tx]=ty;
        dis[x]=dis[y]+1;
    }else{
        ans=min(ans,dis[x]+dis[y]+1);//更新答案
    }
}
int main(){
    int n;
    cin >> n;
    for(int i=1;i<=n;i++){
        fa[i]=i;
    }
    for(int i=1;i<=n;i++){
        int t;
        cin >> t;
        unite(i,t);
    }
    cout << ans;
}