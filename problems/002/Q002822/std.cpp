#include <bits/stdc++.h>
using namespace std;
const int N = 5000 + 10;
const long long inf = 1LL << 60;
bool vis[N];
long long d[N];
long long x[N], y[N];
int main()
{
    int n;
    long long l;
    cin >> n >> l;
    for (int i = 1; i <= n; ++i)
        cin >> x[i] >> y[i];
    fill(d + 1, d + n + 1, inf);
    d[1] = 0;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int u = 0;
        for (int j = 1; j <= n; ++j)
        {
            if (!vis[j] && (!u || d[j] < d[u]))
                u = j;
        }
        if (d[u] == inf)
        {
            cout << -1;
            return 0;
        }
        ans += d[u];
        vis[u] = true;
        for (int j = 1; j <= n; ++j)
        {
            if (vis[j])
                continue;
            long long a = x[u] - x[j], b = y[u] - y[j];
            long long w = a * a + b * b;
            if (w >= l)
                d[j] = min(d[j], w);
        }
    }
    cout << ans;
}
