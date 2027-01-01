#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
long long a[N], f[N], g[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        f[i] = f[i - 1];
        if (i >= 3)
            f[i] = min(f[i], f[i - 3]);
        f[i] += a[i];
    }
    for (int i = n - 1; i >= 0; --i)
    {
        g[i] = g[i + 1] + a[i + 1];
        if (i + 3 <= n)
            g[i] = min(g[i], g[i + 3] + a[i + 3]);
    }
    long long ans = 1LL << 60;
    int cnt = 0;
    while (m--)
    {
        int u, v, c;
        cin >> u >> v >> c;
        long long t = f[u] + c + a[v] + g[v];
        if (t < ans)
            ans = t, cnt = 1;
        else if (t == ans)
            ++cnt;
    }
    cout << ans << " " << cnt;
}
