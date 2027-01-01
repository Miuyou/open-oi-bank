#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
struct Event
{
    int t, u, v;
    bool operator<(const Event &b) const
    {
        return t < b.t;
    }
};
Event a[N];
int f[N], g[N], len[N], cnt[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
        cin >> a[i].t >> a[i].u >> a[i].v;
    sort(a + 1, a + m + 1);
    fill(f + 1, f + n + 1, -1);
    f[1] = 0;
    g[1] = 1;
    for (int l = 1, r; l <= m; l = r)
    {
        r = l;
        while (r <= m && a[r].t == a[l].t)
            ++r;
        for (int i = l; i < r; ++i)
        {
            int u = a[i].u;
            len[i] = f[u] + 1;
            cnt[i] = g[u];
        }
        for (int i = l; i < r; ++i)
        {
            int v = a[i].v;
            if (!len[i])
                continue;
            if (len[i] > f[v])
            {
                f[v] = len[i];
                g[v] = cnt[i];
            }
            else if (len[i] == f[v])
                g[v] = (g[v] + cnt[i]) % mod;
        }
    }
    cout << f[n] << " " << g[n];
}
