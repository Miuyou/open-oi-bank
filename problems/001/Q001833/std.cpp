#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct edge
{
    int y;
    char c;
};
vector<edge> v[N];
vector<int> g[N];
int d[N], que[N];
bool vis[N];
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int x, y;
        char c;
        scanf("%d%d %c", &x, &y, &c);
        v[x].push_back({y, c});
        g[y].push_back(x);
    }
    int l = 0, r = 1;
    que[0] = n;
    fill(d + 1, d + n + 1, -1);
    d[n] = 0;
    while (l < r)
    {
        int x = que[l++];
        for (auto y : g[x])
        {
            if (d[y] != -1)
                continue;
            d[y] = d[x] + 1;
            que[r++] = y;
        }
    }
    if (d[1] == -1)
    {
        puts("-1");
        return 0;
    }
    l = 0;
    r = 1;
    que[0] = 1;
    vis[1] = 1;
    for (int t = d[1] - 1; t >= 0; --t)
    {
        int p = r;
        char c = 'z';
        for (int i = l; i < p; ++i)
        {
            for (auto e : v[que[i]])
                if (d[e.y] == t)
                    c = min(c, e.c);
        }
        putchar(c);
        while (l < p)
        {
            int x = que[l++];
            for (auto e : v[x])
            {
                if (d[e.y] == t && e.c == c && !vis[e.y])
                {
                    vis[e.y] = 1;
                    que[r++] = e.y;
                }
            }
        }
    }
}
