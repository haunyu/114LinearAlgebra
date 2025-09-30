// rref_ll_safe.cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll llgcd(ll a, ll b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b) { ll t = a % b; a = b; b = t; }
    return a;
}

struct Frac {
    ll n, d; // reduced, d>0
    Frac(ll _n=0, ll _d=1) {
        if (_d < 0) _n = -_n, _d = -_d;
        if (_n == 0) { n = 0; d = 1; return; }
        ll g = llgcd(abs(_n), abs(_d));
        n = _n / g; d = _d / g;
    }
    bool isZero() const { return n == 0; }
    bool operator==(const Frac& o) const { return n == o.n && d == o.d; }
};

Frac add(const Frac &A, const Frac &B) {
    ll g = llgcd(A.d, B.d);
    ll bd1 = A.d / g;
    ll dd1 = B.d / g;
    // numerator = A.n * (B.d/g) + B.n * (A.d/g)
    // watch overflow here if values big
    long double t1 = (long double)A.n * (long double)dd1 + (long double)B.n * (long double)bd1;
    if (fabsl(t1) > 9e18) {
        // fallback: might overflow; still try using long double approx (not exact)
    }
    ll num = A.n * dd1 + B.n * bd1; // risk of overflow
    ll den = A.d * dd1;
    return Frac(num, den);
}

Frac subf(const Frac &A, const Frac &B) {
    ll g = llgcd(A.d, B.d);
    ll bd1 = A.d / g;
    ll dd1 = B.d / g;
    ll num = A.n * dd1 - B.n * bd1;
    ll den = A.d * dd1;
    return Frac(num, den);
}

Frac mul(const Frac &A, const Frac &B) {
    // reduce crosswise
    ll g1 = llgcd(llabs(A.n), llabs(B.d));
    ll g2 = llgcd(llabs(B.n), llabs(A.d));
    ll nn = (A.n / g1) * (B.n / g2);
    ll dd = (A.d / g2) * (B.d / g1);
    return Frac(nn, dd);
}

Frac divf(const Frac &A, const Frac &B) {
    ll g1 = llgcd(llabs(A.n), llabs(B.n));
    ll g2 = llgcd(llabs(B.d), llabs(A.d));
    ll nn = (A.n / g1) * (B.d / g2);
    ll dd = (A.d / g2) * (B.n / g1);
    if (dd < 0) { nn = -nn; dd = -dd; }
    return Frac(nn, dd);
}

using Mat = vector<vector<Frac>>;

int rref(Mat &A) {
    int m = (int)A.size();
    if (m == 0) return 0;
    int n = (int)A[0].size();
    int r = 0;
    for (int c=0;c<n && r<m;++c) {
        int sel = -1;
        for (int i=r;i<m;++i) if (!A[i][c].isZero()) { sel=i; break; }
        if (sel == -1) continue;
        if (sel != r) swap(A[sel], A[r]);
        Frac piv = A[r][c];
        // normalize pivot to 1
        for (int j=c;j<n;++j) A[r][j] = divf(A[r][j], piv);
        for (int i=0;i<m;++i) {
            if (i==r) continue;
            if (A[i][c].isZero()) continue;
            Frac factor = A[i][c];
            for (int j=c;j<n;++j) A[i][j] = subf(A[i][j], mul(factor, A[r][j]));
        }
        ++r;
    }
    int rank=0;
    for (int i=0;i<m;++i) {
        bool allz=true;
        for (int j=0;j<n;++j) if (!A[i][j].isZero()) { allz=false; break; }
        if (!allz) ++rank;
    }
    return rank;
}

bool sameRREF(const Mat &A, const Mat &B) {
    if (A.size()!=B.size()) return false;
    if (A.empty()) return B.empty();
    if (A[0].size()!=B[0].size()) return false;
    for (size_t i=0;i<A.size();++i) for (size_t j=0;j<A[0].size();++j) if (!(A[i][j] == B[i][j])) return false;
    return true;
}

int main(int argc,char** argv){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    istream *in=&cin;
    ifstream fin;
    if (argc>1){ fin.open(argv[1]); if(!fin){ cerr<<"Cannot open file\n"; return 1;} in=&fin; }
    int R,C; char sep;
    while ((*in)>>R>>sep>>C) {
        vector<vector<long long>> raw1(R, vector<long long>(C)), raw2(R, vector<long long>(C));
        for (int i=0;i<R;++i) for (int j=0;j<C;++j) (*in)>>raw1[i][j];
        for (int i=0;i<R;++i) for (int j=0;j<C;++j) (*in)>>raw2[i][j];
        Mat A(R, vector<Frac>(C)), B(R, vector<Frac>(C));
        for (int i=0;i<R;++i) for (int j=0;j<C;++j) A[i][j] = Frac(raw1[i][j],1);
        for (int i=0;i<R;++i) for (int j=0;j<C;++j) B[i][j] = Frac(raw2[i][j],1);
        int rA = rref(A), rB = rref(B);
        if (sameRREF(A,B)) cout << "Yes,"<<rA<<"\n"; else cout << "No,"<<rA<<","<<rB<<"\n";
    }
    return 0;
}
