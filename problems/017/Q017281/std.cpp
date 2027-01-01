#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const long long inf = 1LL << 62;
struct event
{
    int x, y, t, w;
    bool operator<(const event &u) const
    {
        return t < u.t;
    }
} e[N];
long long a[N], f[N], g[N];
int main()
{
    int n, m, T;
    cin >> n >> m >> T;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= m; ++i)
        cin >> e[i].x >> e[i].y >> e[i].t >> e[i].w;
    sort(e + 1, e + m + 1);
    fill(f + 2, f + n + 1, inf);
    for (int l = 1, r; l <= m; l = r)
    {
        r = l;
        while (r <= m && e[r].t == e[l].t)
        {
            int x = e[r].x, y = e[r].y, t = e[r].t;
            g[r] = inf;
            if (f[x] != inf)
                g[r] = f[x] + t * a[x] + e[r].w - t * a[y];
            ++r;
        }
        for (int i = l; i < r; ++i)
        {
            int y = e[i].y;
            f[y] = min(f[y], g[i]);
        }
    }
    if (f[n] == inf)
        cout << "NONE";
    else
        cout << f[n] + T * a[n];
}
