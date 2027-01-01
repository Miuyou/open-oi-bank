#include <bits/stdc++.h>
using namespace std;
const int N = 2010, M = 5010;
const long long inf = 1LL << 62;
struct edge
{
    int x, y, w;
} a[M];
int n, m;
long long d[N];
bool vis[N];
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
        cin >> a[i].x >> a[i].y >> a[i].w;
    fill(d + 2, d + n + 1, inf);
    for (int i = 1; i < n; ++i)
        for (int j = 1; j <= m; ++j)
        {
            auto [x, y, w] = a[j];
            if (d[x] != inf)
                d[y] = min(d[y], d[x] + w);
        }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
        {
            auto [x, y, w] = a[j];
            if (vis[x] || (d[x] != inf && d[x] + w < d[y]))
                vis[y] = 1;
        }
    if (d[n] == inf)
        puts("NONE");
    else if (vis[n])
        puts("UNBOUNDED");
    else
        cout << d[n];
}
