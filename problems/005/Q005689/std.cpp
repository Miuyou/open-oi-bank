#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct edge
{
    int y, w;
};
int n, m, c[N], p[30], rk;
bool vis[N];
vector<edge> v[N];
void add(int x)
{
    for (int i = 29; i >= 0; --i)
        if (x >> i & 1)
        {
            if (!p[i])
            {
                p[i] = x;
                ++rk;
                return;
            }
            x ^= p[i];
        }
}
void dfs(int x)
{
    vis[x] = 1;
    for (auto [y, w] : v[x])
    {
        if (!vis[y])
        {
            c[y] = c[x] ^ w;
            dfs(y);
        }
        else
            add(c[x] ^ c[y] ^ w);
    }
}
void read()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
}

int main()
{
    read();
    dfs(1);
    int x = c[n], y = x;
    for (int i = 29; i >= 0; --i)
    {
        x = min(x, x ^ p[i]);
        y = max(y, y ^ p[i]);
    }
    cout << x << " " << y << " " << (1 << rk);
}
