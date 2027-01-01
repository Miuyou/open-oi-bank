#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const int mod = 1000000007;
const long long inf = 1LL << 60;
struct edge
{
    int y, w;
};
vector<edge> v[N];
int d[N], que[N], g[N];
long long f[N];
int main()
{
    int n, m, s, t, l = 0, r = 0;
    cin >> n >> m >> s >> t;
    while (m--)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
        d[y]++;
    }
    fill(f + 1, f + n + 1, inf);
    f[s] = 0;
    g[s] = 1;
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            que[r++] = i;
    while (l < r)
    {
        int x = que[l++];
        for (auto e : v[x])
        {
            int y = e.y;
            if (f[x] != inf)
            {
                long long z = f[x] + e.w;
                if (z < f[y])
                {
                    f[y] = z;
                    g[y] = g[x];
                }
                else if (z == f[y])
                    g[y] = (g[y] + g[x]) % mod;
            }
            if (!--d[y])
                que[r++] = y;
        }
    }
    if (f[t] == inf)
        cout << "Impossible";
    else
        cout << f[t] << " " << g[t];
}
