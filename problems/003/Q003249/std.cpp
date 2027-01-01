#include <bits/stdc++.h>
using namespace std;
const int N = 4;
int d, mod;
struct Matrix
{
    long long a[N][N]{};
    Matrix operator*(const Matrix &b) const
    {
        Matrix c;
        for (int i = 0; i < d; ++i)
            for (int k = 0; k < d; ++k)
            {
                if (!a[i][k])
                    continue;
                for (int j = 0; j < d; ++j)
                    c.a[i][j] = (c.a[i][j] + a[i][k] * b.a[k][j]) % mod;
            }
        return c;
    }
};
Matrix identity()
{
    Matrix a;
    for (int i = 0; i < d; ++i)
        a.a[i][i] = 1 % mod;
    return a;
}
Matrix power(Matrix a, long long n)
{
    Matrix v = identity();
    while (n)
    {
        if (n & 1)
            v = v * a;
        a = a * a;
        n >>= 1;
    }
    return v;
}
int main()
{
    long long n, x, a, b, c;
    cin >> n >> mod >> x >> a >> b >> c;
    d = 4;
    Matrix t;
    t.a[0][0] = a;
    t.a[0][1] = b;
    t.a[0][2] = (b + c) % mod;
    t.a[1][1] = t.a[1][2] = t.a[2][2] = 1 % mod;
    for (int i = 0; i < 3; ++i)
        t.a[3][i] = t.a[0][i];
    t.a[3][3] = 1 % mod;
    Matrix f = power(t, n);
    for (int i : {0, 3})
    {
        long long ans = (f.a[i][0] * x + f.a[i][2] + f.a[i][3] * x) % mod;
        cout << ans << (i == 0 ? ' ' : '\n');
    }
}
