#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long f[410], g[410];
int a[200010];
int main()
{
    int h, q, k = 0;
    cin >> h >> q;
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d", &a[i]);
        k = max(k, a[i]);
    }
    f[0] = f[1] = 1;
    for (int i = 1; i <= h; ++i)
    {
        for (int j = 0; j <= k; ++j)
        {
            long long t = j % 2 ? 0 : f[j / 2];
            for (int u = 0; u <= j; ++u)
                t = (t + f[u] * f[j - u]) % mod;
            g[j] = t * 500000004 % mod;
        }
        copy(g, g + k + 1, f);
    }
    for (int i = 1; i <= q; ++i)
        printf("%lld\n", f[a[i]]);
}
