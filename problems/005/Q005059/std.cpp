#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], l[N], r[N], d[N], c[N];
long long f[N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= m; ++i)
        scanf("%d%d%d", &l[i], &r[i], &d[i]);
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        ++c[x];
        --c[y + 1];
    }
    for (int i = 1; i <= m; ++i)
    {
        c[i] += c[i - 1];
        long long t = 1LL * c[i] * d[i];
        f[l[i]] += t;
        f[r[i] + 1] -= t;
    }
    for (int i = 1; i <= n; ++i)
    {
        f[i] += f[i - 1];
        printf("%lld%c", f[i] + a[i], i == n ? '\n' : ' ');
    }
}
