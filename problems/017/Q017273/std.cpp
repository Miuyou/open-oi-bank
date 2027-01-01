#include <bits/stdc++.h>
using namespace std;
const int N = 41, mod = 1000000007;
int n;
struct mat
{
    int a[N][N];
};
mat operator+(const mat &a, const mat &b)
{
    mat c = {};
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            c.a[i][j] = (a.a[i][j] + b.a[i][j]) % mod;
    return c;
}
mat operator*(const mat &a, const mat &b)
{
    mat c = {};
    for (int i = 1; i <= n; ++i)
    {
        for (int k = 1; k <= n; ++k)
            if (a.a[i][k])
            {
                for (int j = 1; j <= n; ++j)
                {
                    c.a[i][j] = (c.a[i][j] + 1LL * a.a[i][k] * b.a[k][j]) % mod;
                }
            }
    }
    return c;
}
struct block
{
    int len;
    mat p, s, t;
} ans, b;
block join(const block &x, const block &y)
{
    mat w = y.t;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            w.a[i][j] = (w.a[i][j] + 1LL * x.len * y.s.a[i][j]) % mod;
    return {(x.len + y.len) % mod, x.p * y.p, x.s + x.p * y.s, x.t + x.p * w};
}
int main()
{
    int m;
    long long k;
    cin >> n >> m >> k;
    while (m--)
    {
        int x, y;
        cin >> x >> y;
        ++b.p.a[x][y];
    }
    b.len = 1;
    b.s = b.t = b.p;
    for (int i = 1; i <= n; ++i)
        ans.p.a[i][i] = 1;
    for (; k; k >>= 1)
    {
        if (k & 1)
            ans = join(ans, b);
        b = join(b, b);
    }
    cout << ans.t.a[1][n];
}
