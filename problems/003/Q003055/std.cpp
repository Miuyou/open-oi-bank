#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
int f[N], g[N];
int main()
{
    int p, q;
    scanf("%d%d", &p, &q);
    f[0] = 1;
    for (int i = 1; i < p; ++i)
        f[i] = 1LL * f[i - 1] * i % p;
    g[p - 1] = p - 1;
    for (int i = p - 1; i; --i)
        g[i - 1] = 1LL * g[i] * i % p;
    while (q--)
    {
        long long l, r;
        scanf("%lld%lld", &l, &r);
        --l;
        int ans = 1LL * f[r % p] * g[l % p] % p;
        if ((r / p - l / p) % 2)
            ans = p - ans;
        printf("%d\n", ans);
    }
}
