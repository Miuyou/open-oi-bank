#include <bits/stdc++.h>
using namespace std;
const int N = 3010, mod = 998244353;
int m, f[N], p[N];
int sum(int l, int r)
{
    l = max(l, 1);
    r = min(r, m);
    if (l > r)
        return 0;
    return (p[r] - p[l - 1] + mod) % mod;
}
int main()
{
    int n, s, t;
    cin >> n >> m >> s >> t;
    f[s] = 1;
    while (n--)
    {
        int l, r;
        cin >> l >> r;
        for (int x = 1; x <= m; ++x)
            p[x] = (p[x - 1] + f[x]) % mod;
        for (int x = 1; x <= m; ++x)
        {
            int v = (sum(x - r, x - l) + sum(x + l, x + r)) % mod;
            if (l == 0)
                v = (v - f[x] + mod) % mod;
            f[x] = v;
        }
    }
    cout << f[t];
}
