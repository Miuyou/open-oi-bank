#include <bits/stdc++.h>
using namespace std;
const int N = 2;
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
    int k;
    long long n, x, y;
    cin >> k >> n >> mod >> x >> y;
    d = 2;
    Matrix a = identity(), b = a;
    for (int i = 1; i <= k; ++i)
    {
        Matrix t;
        for (int j = 0; j < 2; ++j)
            for (int l = 0; l < 2; ++l)
                scanf("%lld", &t.a[j][l]);
        a = t * a;
        if (i == n % k)
            b = a;
    }
    a = b * power(a, n / k);
    for (int i = 0; i < 2; ++i)
        cout << (a.a[i][0] * x + a.a[i][1] * y) % mod << (i == 0 ? ' ' : '\n');
}
