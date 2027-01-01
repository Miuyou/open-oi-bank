#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N], h[N], s[N];
map<int, int> f[N];
int count(int x, int t)
{
    auto it = f[x].find(t);
    return it == f[x].end() ? 0 : it->second;
}
int main()
{
    int n, q;
    cin >> n >> q;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> h[i];
        ans += h[i];
    }
    for (int i = 2; i <= n; ++i)
    {
        cin >> p[i];
        int u = p[i];
        ++f[u][h[i]];
        s[u] += h[i] >= h[u];
        ans -= min(h[i], h[u]);
    }
    while (q--)
    {
        int x, d;
        cin >> x >> d;
        int u = p[x], a = h[x], b = a + d;
        if (d == 1)
            s[x] -= count(x, a);
        int edges = s[x] + (u && h[u] >= max(a, b));
        ans += d * (1 - edges);
        if (d == -1)
            s[x] += count(x, b);
        if (u)
        {
            if (!--f[u][a])
                f[u].erase(a);
            ++f[u][b];
            s[u] += (b >= h[u]) - (a >= h[u]);
        }
        h[x] = b;
        cout << ans << "\n";
    }
}
