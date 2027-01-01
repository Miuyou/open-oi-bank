#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 19;
long long f[N], g[N];
int main()
{
    int b, n, q;
    cin >> b >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int s, w;
        cin >> s >> w;
        f[s] += w;
        g[s] += 1LL * w * __builtin_popcount((unsigned)s);
    }
    for (int i = 0; i < b; ++i)
    {
        for (int s = 0; s < (1 << b); ++s)
        {
            if (s & (1 << i))
            {
                f[s] += f[s ^ (1 << i)];
                g[s] += g[s ^ (1 << i)];
            }
        }
    }
    while (q--)
    {
        int s;
        cin >> s;
        cout << ((1LL + __builtin_popcount((unsigned)s)) * f[s] - g[s]) << '\n';
    }
}
