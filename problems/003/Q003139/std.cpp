#include <bits/stdc++.h>
using namespace std;
long long d[1000010], a[1000010], b[1000010];
int main()
{
    int n, q, m;
    cin >> n >> q >> m;
    d[0] = 1 % m;
    for (int i = 2; i <= n; ++i)
        d[i] = (i - 1) * (d[i - 1] + d[i - 2]) % m;
    long long w = 1;
    for (int t = 2; t <= n; ++t)
    {
        long long x = w * d[n - t] % m;
        a[t] = (a[t - 1] + x * (t - 1)) % m;
        b[t] = (b[t - 1] + x * (n - t)) % m;
        w = w * (n - t) % m;
    }
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        printf("%lld %lld\n", (a[r] - a[l - 1] + m) % m, (b[r] - b[l - 1] + m) % m);
    }
}
