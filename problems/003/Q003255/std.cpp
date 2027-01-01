#include <bits/stdc++.h>
using namespace std;
const int N = 405;
int n;
struct Matrix
{
    bitset<N> a[N];
    Matrix operator*(const Matrix &b) const
    {
        Matrix c;
        for (int i = 0; i <= n; ++i)
            for (int j = 0; j <= n; ++j)
                if (a[i][j])
                    c.a[i] ^= b.a[j];
        return c;
    }
};
int main()
{
    long long k;
    string s, t;
    cin >> n >> k >> s >> t;
    Matrix a, b;
    bitset<N> x;
    for (int i = 0; i < n; ++i)
    {
        string row;
        cin >> row;
        for (int j = 0; j < n; ++j)
            a.a[i][j] = row[j] - '0';
        a.a[i][n] = t[i] - '0';
        x[i] = s[i] - '0';
    }
    x[n] = a.a[n][n] = 1;
    for (int i = 0; i <= n; ++i)
        b.a[i][i] = 1;
    while (k)
    {
        if (k & 1)
            b = b * a;
        a = a * a;
        k >>= 1;
    }
    for (int i = 0; i < n; ++i)
        cout << ((b.a[i] & x).count() & 1);
}
