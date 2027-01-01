#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 21;
int d[22], a[22][30], h[N], f[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        int l, r;
        cin >> d[i] >> l >> r;
        for (int u = 0; u < m; ++u)
        {
            for (int x = 0; x < m; ++x)
            {
                int t = (x + u) % m;
                if (l <= t && t <= r)
                    a[i][u] |= 1 << x;
            }
        }
    }
    int lim = 1 << n;
    f[0] = (1 << m) - 1;
    for (int s = 1; s < lim; ++s)
    {
        h[s] = (h[s & (s - 1)] + d[__builtin_ctz(s) + 1]) % m;
        for (int x = s; x; x &= x - 1)
        {
            int i = __builtin_ctz(x) + 1, t = s ^ (1 << (i - 1));
            f[s] |= f[t] & a[i][h[t]];
        }
    }
    for (int x = 0; x < m; ++x)
        cout << (f[lim - 1] >> x & 1);
}
