#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int deg[N], d[N], ans[N], q[N];
vector<int> g[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int u, v, c;
        cin >> u >> v >> c;
        int x = 2 * (u - 1) + c, y = 2 * (v - 1) + 1 - c;
        g[y].push_back(x);
        ++deg[x];
    }
    int l = 0, r = 0;
    for (int i = 0; i < 2 * n; ++i)
    {
        if (!deg[i])
        {
            ans[i] = -1;
            q[r++] = i;
        }
    }
    while (l < r)
    {
        int x = q[l++];
        for (int y : g[x])
        {
            if (ans[y])
                continue;
            if (ans[x] == -1)
                ans[y] = 1;
            else if (--deg[y] == 0)
                ans[y] = -1;
            else
                continue;
            d[y] = d[x] + 1;
            q[r++] = y;
        }
    }
    for (int i = 0; i < 2 * n; ++i)
    {
        if (!ans[i])
            cout << "D -1\n";
        else
            cout << (ans[i] == 1 ? 'W' : 'L') << ' ' << d[i] << '\n';
    }
}
