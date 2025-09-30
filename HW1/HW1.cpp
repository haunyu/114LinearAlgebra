//#include<bits/stdc++.h>
#include<iostream>
#include<vector>
#include<fstream>
#include<algorithm>
using namespace std;
ifstream fin; 
int R=0,C=0;
string s;
int gcd(int a,int b){
    a = abs(a);
    b = abs(b);
    if (a == 0) return b;
    if (b == 0) return a;
    while (b != 0) {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}
struct Frac{
    int n,d;
    Frac(int in_n=0,int in_d=1){
        if(in_d<0){in_n=-in_n;in_d=-in_d;}
        if(in_n==0){n=0;d=1;return;}
        int GCD=gcd(in_n,in_d);
        n=in_n/GCD;
        d=in_d/GCD;
    }
    Frac operator+(Frac f){
        int GCD=gcd(d,f.d);
        int a=d/GCD;
        int b=f.d/GCD;
        int t1=n*b+f.n*a;
        int t2=d*b;
        return Frac(t1,t2);
    }
    Frac operator-(Frac f){
        if(f.iszero())return *this;
        int GCD=gcd(d,f.d);
        int a=d/GCD;
        int b=f.d/GCD;
        int t1=n*b-f.n*a;
        int t2=d*b;
        return Frac(t1,t2);
    }
    Frac operator*(Frac f){
        return Frac(n*f.n,d*f.d);
    }
    Frac operator/(Frac f){
        return Frac(n*f.d,d*f.n);
    }
    bool operator==(Frac f){
        return n==f.n&&d==f.d;
    }
    bool iszero(){
        return n==0;
    }
};

using Mat = vector<vector<Frac>>;
int Rank(Mat &m1){
    int rank=0;
    for(int i=0;i<R;i++){
        int z=1;
        for(int j=0;j<C;j++){
            if(!m1[i][j].iszero()){
                z=0;
                break;
            }
        }
        if(z==0)rank++;
    }
    return rank;
}
int solve(Mat &m){
    int row=0;
    for(int j=0;j<C;j++){
        int lead=-1;
        for(int k=row;k<R;k++){
           if(!m[k][j].iszero()){
                lead=k;
                break;
           }
        }
        if(lead==-1)continue;
        swap(m[lead],m[row]);
        Frac t=m[row][j];
        //化簡為1開頭
        for(int x=j;x<C;x++){
            m[row][x]=m[row][x]/t;
        }
        for(int i=0;i<R;i++){
            if(i==row)continue;
            if(m[i][j].iszero())continue;
            Frac f=m[i][j];
            for(int y=j;y<C;y++){
                m[i][y]=m[i][y]-(f*m[row][y]);//減去當前行(i)首*目標行(row)
            }
        }
        row++;
    }
    return row;
    //return Rank(m);
}

bool same(Mat m1,Mat m2){
    if(m1.empty()){
        return m2.empty();
    }
    for(int i=0;i<m1.size();i++){
        for(int j=0;j<m1[0].size();j++){
            if(!(m1[i][j]==m2[i][j])){
                return false;
            }
        }
    }
    return true;
}



int main(int argc,char* argv[]) 
{ 
    fin.open(argv[1]);  
    if (!fin.is_open()) {
        cout << "File open failed!" << endl;
        return 1;
    }
    int ca=0;
    while(fin>>R>>s>>C){
        if(ca!=0)cout<<endl;
        ca++;
        Mat m1(R, vector<Frac>(C)), m2(R, vector<Frac>(C));
        //輸入+化成分數
        for(int i=0;i<R;i++){
            for(int j=0;j<C;j++){
                int t;
                fin>>t;
                m1[i][j] = Frac(t,1);
            }
        }
        for(int i=0;i<R;i++){
            for(int j=0;j<C;j++){
                int t;
                fin>>t;
                m2[i][j] = Frac(t,1);
            }
        }
        //////////////////////////
        // Debug prints - add temporarily
        // cerr << "DEBUG: R="<<R<<" C="<<C<<"\n";
        // cerr << "RAW m1:\n";
        // for(int i=0;i<R;i++){
        //     for(int j=0;j<C;j++) cerr << m1[i][j].n << "/" << m1[i][j].d << " ";
        //     cerr << "\n";
        // }
        // cerr << "RAW m2:\n";
        // for(int i=0;i<R;i++){
        //     for(int j=0;j<C;j++) cerr << m2[i][j].n << "/" << m2[i][j].d << " ";
        //     cerr << "\n";
        // }

        //////////////////////////
        int rank_a=solve(m1);
        int rank_b=solve(m2);
        
        // cout<<"m1\n";
        // for(int i=0;i<R;i++){
        //     for(int j=0;j<C;j++){
        //         cout<<m1[i][j].n<<"/"<<m1[i][j].d<<" ";
        //     }
        //     cout<<endl;
        // }
        // cout<<endl;
        // cout<<"m2\n";
        // for(int i=0;i<R;i++){
        //     for(int j=0;j<C;j++){
        //         cout<<m2[i][j].n<<"/"<<m2[i][j].d<<" ";
        //     }
        //     cout<<endl;
        // }
        // cout<<endl;


        if(same(m1,m2)){
            cout<<"Yes,"<<rank_a;
        }
        else{
            cout<<"No,"<<rank_a<<","<<rank_b;
        }

    }
    
    

}