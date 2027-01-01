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
int main()
{
    int n, m, k = 0, cnt = 0;
    long long ans = 0;
    bool ok = true;
    cin >> n >> m;
    init(n);
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w, t;
        scanf("%d%d%d%d", &x, &y, &w, &t);
        if (t == 0)
            e[++k] = {x, y, w};
        if (t == 1)
        {
            if (!merge(x, y))
                ok = false;
            ans += w;
            cnt++;
        }
    }
    sort(e + 1, e + k + 1);
    for (int i = 1; i <= k; ++i)
    {
        if (merge(e[i].x, e[i].y))
        {
            cnt++;
            ans += e[i].w;
        }
    }
    cout << (ok && cnt == n - 1 ? ans : -1);
}
