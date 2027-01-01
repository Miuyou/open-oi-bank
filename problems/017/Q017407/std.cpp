#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> e[N];
int g[N], vis[N], c[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        e[x].push_back(y);
    }
    for (int x = 1; x <= n; ++x)
    {
        for (int y : e[x])
            vis[g[y]] = x;
        while (vis[g[x]] == x)
            ++g[x];
    }
    int s = 0;
    for (int i = 1; i <= k; ++i)
    {
        int x;
        cin >> x;
        ++c[x];
        s ^= g[x];
    }
    long long ans = 0;
    for (int x = 1; x <= n; ++x)
        for (int y : e[x])
            if (!(s ^ g[x] ^ g[y]))
                ans += c[x];
    cout << ans;
}
