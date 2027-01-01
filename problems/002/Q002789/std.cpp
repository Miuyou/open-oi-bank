#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> g[N];
long long d[N];
bool vis[N];
queue<int> q;
int main()
{
    int n, m, s;
    cin >> n >> m >> s;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &d[i]);
    bool ok = d[s] == 0;
    while (m--)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        if (d[x] == -1)
            continue;
        if (d[y] == -1 || d[y] > d[x] + w)
            ok = false;
        if (d[y] == d[x] + w)
            g[x].push_back(y);
    }
    vis[s] = true;
    q.push(s);
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int y : g[x])
        {
            if (vis[y])
                continue;
            vis[y] = true;
            q.push(y);
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        if (d[i] != -1 && !vis[i])
            ok = false;
    }
    cout << (ok ? "YES" : "NO");
}
