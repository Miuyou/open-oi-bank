#include <bits/stdc++.h>
using namespace std;
const int N = 42;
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
int a[20005][N], b[N][20005];
long long x[20005], y[N], z[N];
int main()
{
    int n;
    long long k;
    cin >> n >> d >> k >> mod;
    for (int i = 0; i < n; ++i)
        scanf("%lld", &x[i]);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < d; ++j)
            scanf("%d", &a[i][j]);
    for (int i = 0; i < d; ++i)
        for (int j = 0; j < n; ++j)
            scanf("%d", &b[i][j]);
    if (k)
    {
        Matrix t;
        for (int i = 0; i < d; ++i)
        {
            for (int j = 0; j < n; ++j)
            {
                y[i] = (y[i] + b[i][j] * x[j]) % mod;
                for (int h = 0; h < d; ++h)
                    t.a[i][h] = (t.a[i][h] + 1LL * b[i][j] * a[j][h]) % mod;
            }
        }
        t = power(t, k - 1);
        for (int i = 0; i < d; ++i)
            for (int j = 0; j < d; ++j)
                z[i] = (z[i] + t.a[i][j] * y[j]) % mod;
        for (int i = 0; i < n; ++i)
        {
            x[i] = 0;
            for (int j = 0; j < d; ++j)
                x[i] = (x[i] + z[j] * a[i][j]) % mod;
        }
    }
    for (int i = 0; i < n; ++i)
        printf("%lld%c", x[i], i == n - 1 ? '\n' : ' ');
}
