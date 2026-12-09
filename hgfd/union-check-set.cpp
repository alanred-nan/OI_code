#include <bits/stdc++.h>
using namespace std;
int fa[8000007];
int find(int x){
    if(fa[x]==x) return x;
    else return fa[x]=find(fa[x]);
}
void unite(int x,int y){
    x=find(x);
    y=find(y);
    if(x!=y){
        fa[x]=y;
    }
}
int main(){
    int n,m,p;
    cin >> n >> m >> p;
    for(int i=1;i<=n;i++){
        fa[i]=i;
    }
    for(int i=1;i<=m;i++){
        int x,y;
        cin >> x >> y;
        unite(x,y);
    }
    for(int i=1;i<=p;i++){
        int x,y;
        cin >> x >> y;
        cout <<(find(x)==find(y)?"Yes\n":"No\n");
    }
}