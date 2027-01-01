#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> g[N], a[N];
int id[N], d[N], zero, one;
void add(int x)
{
    if (!d[x])
        --zero, ++one;
    else if (d[x] == 1)
        --one;
    ++d[x];
}
void join(int x, int y)
{
    if (x == y)
        return;
    if (a[x].size() > a[y].size())
        swap(x, y);
    for (int u : a[x])
    {
        for (int v : g[u])
            if (id[v] == y)
            {
                add(u);
                add(v);
            }
    }
    for (int u : a[x])
    {
        id[u] = y;
        a[y].push_back(u);
    }
    vector<int>().swap(a[x]);
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    zero = n;
    for (int i = 1; i <= n; ++i)
    {
        id[i] = i;
        a[i].push_back(i);
    }
    for (int i = 1; i <= m; ++i)
    {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        join(id[x], id[y]);
        cout << zero << " " << one << "\n";
    }
}
