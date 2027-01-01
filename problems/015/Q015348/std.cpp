#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> g[N];
int d[N], src[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    fill(d + 1, d + n + 1, -1);
    queue<int> q;
    while (k--)
    {
        int x;
        cin >> x;
        src[x] = x;
        d[x] = 0;
        q.push(x);
    }
    while (m--)
    {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        for (int v : g[u])
        {
            if (d[v] < 0)
            {
                d[v] = d[u] + 1;
                src[v] = src[u];
                q.push(v);
            }
            else if (d[v] == d[u] + 1 && src[v] != src[u])
                src[v] = -1;
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            cout << " ";
        cout << src[i];
    }
}
