#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int M = 300000 + 10;
struct edge
{
    int x, y, w;
    bool operator<(const edge &t) const
    {
        return w < t.w;
    }
};
edge e[M];
int fa[N], sz[N];
void init(int n)
{
    for (int i = 1; i <= n; ++i)
    {
        fa[i] = i;
        sz[i] = 1;
    }
}
int find(int x)
{
    if (x == fa[x])
        return x;
    return fa[x] = find(fa[x]);
}
bool merge(int x, int y)
{
    x = find(x);
    y = find(y);
    if (x == y)
        return false;
    if (sz[x] < sz[y])
        swap(x, y);
    fa[y] = x;
    sz[x] += sz[y];
    return true;
}
int bal[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= k; ++i)
    {
        int x;
        scanf("%d", &x);
        bal[x]++;
    }
    for (int i = 1; i <= k; ++i)
    {
        int x;
        scanf("%d", &x);
        bal[x]--;
    }
    init(n);
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d%d", &e[i].x, &e[i].y, &e[i].w);
    }
    sort(e + 1, e + m + 1);
    long long ans = 0;
    for (int i = 1; i <= m; ++i)
    {
        int x = find(e[i].x), y = find(e[i].y);
        if (x == y)
            continue;
        if (1LL * bal[x] * bal[y] < 0)
        {
            ans += 1LL * e[i].w * min(abs(bal[x]), abs(bal[y]));
        }
        int t = bal[x] + bal[y];
        merge(x, y);
        bal[find(x)] = t;
    }
    for (int i = 1; i <= n; ++i)
    {
        if (fa[i] == i && bal[i])
            ans = -1;
    }
    cout << ans;
}
