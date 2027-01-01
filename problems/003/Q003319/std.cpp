#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> v[N];
int a[N], d[N], que[N];
long long f[N], g[N];
int main()
{
    int n, m, l = 0, r = 0;
    long long t;
    cin >> n >> m >> t;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        f[i] = g[i] = a[i];
    }
    while (m--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        d[y]++;
    }
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            que[r++] = i;
    while (l < r)
    {
        int x = que[l++];
        if (f[x] > t)
        {
            cout << -1;
            return 0;
        }
        for (auto y : v[x])
        {
            f[y] = max(f[y], f[x] + a[y]);
            if (!--d[y])
                que[r++] = y;
        }
    }
    for (int i = n - 1; i >= 0; --i)
    {
        int x = que[i];
        for (auto y : v[x])
            g[x] = max(g[x], g[y] + a[x]);
    }
    for (int i = 1; i <= n; ++i)
        printf("%lld%c", t - f[i] - g[i] + a[i], i < n ? ' ' : '\n');
}
