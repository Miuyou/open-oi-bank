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
int a[N];
int main()
{
    int n, m, cnt = 0;
    long long b, sum = 0;
    cin >> n >> m >> b;
    init(n);
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d%d", &e[i].x, &e[i].y, &e[i].w);
    }
    sort(e + 1, e + m + 1);
    for (int i = 1; i <= m; ++i)
    {
        if (!merge(e[i].x, e[i].y))
            continue;
        a[++cnt] = e[i].w;
        sum += e[i].w;
    }
    if (cnt < n - 1 || b < n - 1)
    {
        cout << -1;
        return 0;
    }
    int ans = 0;
    while (sum > b)
    {
        sum -= a[cnt--] - 1;
        ans++;
    }
    cout << ans;
}
