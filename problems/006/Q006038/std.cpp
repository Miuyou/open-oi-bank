#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
int n;
struct node
{
    int a[65][65];
};
node mul(const node &x, const node &y)
{
    node z = {};
    for (int i = 1; i <= n; ++i)
        for (int k = 1; k <= n; ++k)
            if (x.a[i][k])
                for (int j = 1; j <= n; ++j)
                    z.a[i][j] = (z.a[i][j] + 1LL * x.a[i][k] * y.a[k][j]) % mod;
    return z;
}
int main()
{
    long long k;
    cin >> n >> k;
    node f = {}, g = {};
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            cin >> f.a[i][j];
    ++n;
    f.a[n - 1][n] = f.a[n][n] = 1;
    for (int i = 1; i <= n; ++i)
        g.a[i][i] = 1;
    for (++k; k; k >>= 1)
    {
        if (k & 1)
            g = mul(g, f);
        f = mul(f, f);
    }
    cout << g.a[1][n];
}
