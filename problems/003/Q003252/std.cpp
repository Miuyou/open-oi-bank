#include <bits/stdc++.h>
using namespace std;
const int N = 52;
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
    int n, m, s, t;
    long long k;
    cin >> n >> m >> k >> s >> t;
    d = n + 1;
    mod = 1000000007;
    Matrix a;
    while (m--)
    {
        int u, v;
        scanf("%d%d", &u, &v);
        ++a.a[u - 1][v - 1];
    }
    a.a[t - 1][n] = a.a[n][n] = 1;
    cout << power(a, k + 1).a[s - 1][n];
}
