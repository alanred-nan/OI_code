#include <bits/stdc++.h>
using namespace std;
struct f{
    int fr,to;
};
int low[500007],dfn[500007],cnt,tot,st[500007],top,oto,bridge[500007],vis[500007];
vector <pair<int,int> > e[500007];
vector <f> ans;
void tarjan(int nx,int root,int edge_fa){
    dfn[nx]=low[nx]=++tot;
    for(auto it:e[nx]){
        if(it.second==edge_fa) continue;
        if(!dfn[it.first]){
            tarjan(it.first,root,it.second);
            low[nx]=min(low[nx],low[it.first]);
            if(low[it.first]>dfn[nx]){
                ans.push_back({nx,it.first});
                bridge[it.second]=1;
            }
        }else{
            low[nx]=min(low[nx],dfn[it.first]);
        }
    }
}
/*
void dfs(int x){
    vis[x]=1;
    ans[cnt].push_back(x);
    for(auto it:e[x]){
        if(bridge[it.second])continue;
        if(!vis[it.first])dfs(it.first);
    }
}
*/
int read(){
    char ch=getchar();
    int ret=0;
    while(!isdigit(ch)) ch=getchar();
    while(isdigit(ch)){
        ret=ret*10+ch-'0';
        ch=getchar();
    }
    return ret;
}
void write(int x){
    if(x<0){
        putchar('-');
        x=-x;
    }
    if(x>=10){
        write(x/10);
    }
    putchar(x%10+'0');
    return ;
}
bool TMK(f x,f y){
    return (x.fr==y.fr)?(x.to<y.to):(x.fr<y.fr);
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n=read();
    int m=read();
    for(int i=1;i<=m;i++){
        int u=read();
        int v=read();
        e[u].push_back({v,oto});
        e[v].push_back({u,oto});
        oto++;
    }
    for(int i=1;i<=n;i++){
        if(!dfn[i]){
            tarjan(i,i,-1);
        }
    }
    /*
    for(int i=1;i<=n;i++){
        if(!vis[i]){
            ++cnt;
            dfs(i);
        }
    }
    */
    sort(ans.begin(),ans.end(),TMK);
    for(auto it:ans){
        cout << it.fr << " " << it.to<<"\n";
    }
}