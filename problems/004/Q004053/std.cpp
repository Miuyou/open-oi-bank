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
} hist[N];
int ec[N], trees, tot, top;
void calc(int x, int d)
{
    if (ec[x] == sz[x] - 1)
    {
        trees += d;
        tot += d * sz[x];
    }
}
void join(int x, int y)
{
    x = find(x);
    y = find(y);
    if (sz[x] < sz[y])
        swap(x, y);
    hist[++top] = {x, y};
    calc(x, -1);
    if (x != y)
    {
        calc(y, -1);
        fa[y] = x;
        sz[x] += sz[y];
        ec[x] += ec[y];
    }
    ++ec[x];
    calc(x, 1);
}
void undo()
{
    auto [x, y] = hist[top--];
    calc(x, -1);
    --ec[x];
    if (x != y)
    {
        fa[y] = y;
        sz[x] -= sz[y];
        ec[x] -= ec[y];
        calc(y, 1);
    }
    calc(x, 1);
}
vector<Edge> seg[N * 4];
void add(int p, int l, int r, int a, int b, Edge v)
{
    if (a <= l && r <= b)
    {
        seg[p].push_back(v);
        return;
    }
    int m = (l + r) / 2;
    if (a <= m)
        add(p * 2, l, m, a, b, v);
    if (b > m)
        add(p * 2 + 1, m + 1, r, a, b, v);
}
void dfs(int p, int l, int r)
{
    int cur = top;
    for (auto t : seg[p])
        join(t.x, t.y);
    if (l == r)
    {
        printf("%d %d\n", trees, tot);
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
    int n, m, q;
    cin >> n >> m >> q;
    init(n);
    trees = tot = n;
    while (m--)
    {
        int x, y, l, r;
        scanf("%d%d%d%d", &x, &y, &l, &r);
        add(1, 1, q, l, r, {x, y});
    }
    dfs(1, 1, q);
}
