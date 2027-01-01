#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const int mod = 1000000007;
struct edge
{
    int y, w;
};
vector<edge> v[N];
int f[N], g[N], d[N], que[N];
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
    f[s] = 1;
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            que[r++] = i;
    while (l < r)
    {
        int x = que[l++];
        for (auto e : v[x])
        {
            int y = e.y;
            f[y] = (f[y] + f[x]) % mod;
            g[y] = (g[y] + g[x] + 1LL * e.w * f[x]) % mod;
            if (!--d[y])
                que[r++] = y;
        }
    }
    cout << g[t];
}
