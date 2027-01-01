#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N];
vector<int> e[N];

int main()
{
    int n, m, h, u;
    cin >> n >> m >> h >> u;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        e[x].push_back(y);
        e[y].push_back(x);
    }
    int ans = a[u], cnt = 0;
    while (h--)
    {
        int t, j, r;
        cin >> t >> j >> r;
        int v = e[u][j - 1];
        __int128_t x = (__int128_t)r * e[v].size() * (1LL << (a[v] / t));
        __int128_t y = (__int128_t)1000000 * e[u].size() * (1LL << (a[u] / t));
        if (x < y)
        {
            u = v;
            ++cnt;
            ans = min(ans, a[u]);
        }
    }
    cout << u << ' ' << cnt << ' ' << ans << '\n';
}
