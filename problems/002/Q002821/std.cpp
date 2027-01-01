#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int M = 300000 + 10;
struct edge
{
    int x, y;
    long long w;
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
    cin >> n >> m;
    init(n);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        e[i] = {x, y, 2LL * w + a[x] + a[y]};
    }
    sort(e + 1, e + m + 1);
    long long ans = *min_element(a + 1, a + n + 1);
    for (int i = 1; i <= m; ++i)
    {
        if (!merge(e[i].x, e[i].y))
            continue;
        ans += e[i].w;
        cnt++;
    }
    cout << (cnt == n - 1 ? ans : -1);
}
