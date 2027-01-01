#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
int m;
struct node
{
    int w, c[205];
};
node join(const node &x, const node &y)
{
    node z = {};
    z.w = x.w * y.w % m;
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < m; ++j)
        {
            int k = (i * y.w + j) % m;
            z.c[k] = (z.c[k] + 1LL * x.c[i] * y.c[j]) % mod;
        }
    return z;
}
int main()
{
    int n, r;
    long long k;
    cin >> n >> k >> m >> r;
    node f = {}, g = {};
    f.w = 10 % m;
    g.w = 1 % m;
    g.c[0] = 1;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        ++f.c[x % m];
    }
    for (; k; k >>= 1)
    {
        if (k & 1)
            g = join(g, f);
        f = join(f, f);
    }
    cout << g.c[r];
}
