#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int d[N], mask[N];
vector<pair<int, int>> g[N];
int main()
{
    int n, m;
    cin >> n >> m;
    queue<int> q;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        cin >> a;
        d[i] = a ? 0 : -1;
        if (a)
            q.push(i);
    }
    while (m--)
    {
        int u, v, c;
        cin >> u >> v >> c;
        g[u].push_back({v, c});
    }
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (auto [y, c] : g[x])
        {
            mask[y] |= 1 << (c - 1);
            if (d[y] < 0 && mask[y] == 3)
            {
                d[y] = d[x] + 1;
                q.push(y);
            }
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            cout << " ";
        cout << d[i];
    }
}
