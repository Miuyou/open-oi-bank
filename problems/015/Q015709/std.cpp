#include <bits/stdc++.h>
using namespace std;
const int N = 1510;
const long long inf = 1LL << 60;
struct Edge
{
    int u, v, w;
};
int n, t;
vector<Edge> e;
long long d[N], h[N];
void add(int u, int v, int a, int b)
{
    if (u > v)
    {
        a -= t;
        b -= t;
    }
    e.push_back({u, v, b});
    e.push_back({v, u, -a});
}
bool solve(long long d[])
{
    fill(d + 1, d + n + 1, inf);
    d[1] = 0;
    for (int i = 1; i <= n; ++i)
    {
        bool change = false;
        for (auto [u, v, w] : e)
        {
            if (d[u] != inf && d[v] > d[u] + w)
            {
                d[v] = d[u] + w;
                change = true;
            }
        }
        if (!change)
            return true;
    }
    return false;
}
int main()
{
    int m, k;
    cin >> n >> m >> t >> k;
    for (int i = 1; i <= n; ++i)
    {
        int l, r;
        cin >> l >> r;
        add(i, i % n + 1, l, r);
    }
    while (m--)
    {
        int u, v, a, b;
        cin >> u >> v >> a >> b;
        add(u, v, a, b);
    }
    if (!solve(d))
    {
        cout << "-1 -1";
        return 0;
    }
    for (auto &x : e)
        swap(x.u, x.v);
    solve(h);
    cout << -h[k] << " " << d[k];
}
