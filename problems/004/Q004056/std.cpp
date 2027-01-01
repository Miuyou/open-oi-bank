#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int fa[N], sz[N];
int find(int x)
{
    while (fa[x] != x)
        x = fa[x];
    return x;
}
void init(int n)
{
    for (int i = 1; i <= n; ++i)
    {
        fa[i] = i;
        sz[i] = 1;
    }
}
struct Edge
{
    int x, y;
};
int hist[N], top;
void join(int x, int y)
{
    x = find(x);
    y = find(y);
    if (x == y)
        return;
    if (sz[x] < sz[y])
        swap(x, y);
    hist[++top] = y;
    fa[y] = x;
    sz[x] += sz[y];
}
void undo()
{
    int y = hist[top--];
    sz[fa[y]] -= sz[y];
    fa[y] = y;
}
struct Road
{
    int u, v;
    long long l, r;
} e[N];
long long a[N], tot, len, best, start;
int x0, target;
vector<Edge> seg[N * 4];
void add(int p, int l, int r, int a0, int b, Edge v)
{
    if (a0 <= l && r <= b)
    {
        seg[p].push_back(v);
        return;
    }
    int m = (l + r) / 2;
    if (a0 <= m)
        add(p * 2, l, m, a0, b, v);
    if (b > m)
        add(p * 2 + 1, m + 1, r, a0, b, v);
}
void dfs(int p, int l, int r)
{
    int cur = top;
    for (auto t : seg[p])
        join(t.x, t.y);
    if (l == r)
    {
        if (find(x0) == find(target))
        {
            long long d = a[l + 1] - a[l];
            tot += d;
            len += d;
            if (len > best)
            {
                best = len;
                start = a[l + 1] - len;
            }
        }
        else
            len = 0;
    }
    else
    {
        int m = (l + r) / 2;
        dfs(p * 2, l, m);
        dfs(p * 2 + 1, m + 1, r);
    }
    while (top > cur)
        undo();
}
int main()
{
    int n, m, k = 0;
    long long d;
    cin >> n >> m >> d >> x0 >> target;
    init(n);
    a[++k] = 1;
    a[++k] = d + 1;
    for (int i = 1; i <= m; ++i)
    {
        Road &t = e[i];
        scanf("%d%d%lld%lld", &t.u, &t.v, &t.l, &t.r);
        a[++k] = t.l;
        a[++k] = t.r + 1;
    }
    sort(a + 1, a + k + 1);
    k = unique(a + 1, a + k + 1) - a - 1;
    for (int i = 1; i <= m; ++i)
    {
        Road t = e[i];
        int l = lower_bound(a + 1, a + k + 1, t.l) - a;
        int r = lower_bound(a + 1, a + k + 1, t.r + 1) - a;
        add(1, 1, k - 1, l, r - 1, {t.u, t.v});
    }
    dfs(1, 1, k - 1);
    cout << tot << " " << start << " " << best << "\n";
}
