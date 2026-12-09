#include <bits/stdc++.h>
using namespace std;
int n,m,fa[100007];
struct node{
    int u,v,w;
};
node e[100007];
bool cmp(node x,node y){
    return x.w>y.w;
}
int find(int x){
    if(fa[x]!=x){
        return fa[x]=find(fa[x]);
    }
    return fa[x];
}
void unite(int x,int y){
    x=find(x);
    y=find(y);
    if(x!=y){
        fa[x]=y;
    }
}
int main(){
    cin >> n >> m;
    for(int i=1;i<=n<<1;i++){
        fa[i]=i;
    }
    for(int i=1;i<=m;i++){
        cin >> e[i].u >> e[i].v >> e[i].w;
    }
    sort(e+1,e+m+1,cmp);
    for(int i=1;i<=m;i++){
        unite(e[i].u,e[i].v+n);
        unite(e[i].u+n,e[i].v);
        if(find(e[i].u)==find(e[i].u+n)||find(e[i].v)==find(e[i].v+n)){
            cout << e[i].w;
            return 0;
        }
    }
    cout << 0;
    return 0;
}