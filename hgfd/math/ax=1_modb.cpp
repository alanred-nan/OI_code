#include <bits/stdc++.h>
using namespace std;
int x,y;
int exgcd(int a,int b){
    if(b==0){
        x=1;
        y=0;
        return a;
    }else{
        int ret=exgcd(b,a%b);
        int x_=x;
        x=y;
        y=x_-(a/b)*y;
        return ret;
    }
}
int main(){//ax=c(mod b)  => ax=-b+1  =>ax+bk=1
    int a,b;//仅当gcd(a,b)|c 有解
    cin >> a >> b;
    exgcd(a,b);//ax+by=gcd(x,y) [gcd(x,y)=1];
    cout << (x%b+b)%b;//x可能非最小或<0
}
