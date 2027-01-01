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
long long x[N];
int main()
{
    long long n;
    cin >> d >> n >> mod;
    for (int i = 0; i < d; ++i)
        cin >> x[i];
    Matrix a;
    for (int i = 0; i < d; ++i)
    {
        long long c;
        cin >> c;
        a.a[0][i] = (c % mod + mod) % mod;
        if (i)
            a.a[i][i - 1] = 1 % mod;
    }
    if (n < d)
    {
        cout << x[n];
        return 0;
    }
    a = power(a, n - d + 1);
    long long ans = 0;
    for (int i = 0; i < d; ++i)
        ans = (ans + a.a[0][i] * x[d - 1 - i]) % mod;
    cout << ans;
}
