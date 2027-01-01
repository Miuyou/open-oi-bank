#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> pre[N];
int d[N][2];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    memset(d, -1, sizeof(d));
    queue<pair<int, int>> q;
    while (k--)
    {
        int x, b;
        cin >> x >> b;
        d[x][b] = 0;
        q.push({x, b});
    }
    while (m--)
    {
        int u, v;
        cin >> u >> v;
        pre[v].push_back(u);
    }
    while (!q.empty())
    {
        auto [v, b] = q.front();
        q.pop();
        for (int u : pre[v])
            if (d[u][1 - b] < 0)
            {
                d[u][1 - b] = d[v][b] + 1;
                q.push({u, 1 - b});
            }
    }
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            cout << " ";
        cout << d[i][0];
    }
}
