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
int ask[N];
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
        if (ask[l])
            printf("%d\n", sz[find(ask[l])]);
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
    int n, q;
    cin >> n >> q;
    init(n);
    map<pair<int, int>, pair<int, int>> state;
    for (int i = 1; i <= q; ++i)
    {
        int op, x, y;
        scanf("%d%d", &op, &x);
        if (op == 3)
        {
            ask[i] = x;
            continue;
        }
        scanf("%d", &y);
        if (x > y)
            swap(x, y);
        auto &[cnt, start] = state[{x, y}];
        if (op == 1)
        {
            if (!cnt)
                start = i;
            ++cnt;
        }
        else if (--cnt == 0)
            add(1, 1, q, start, i - 1, {x, y});
    }
    for (auto [e, v] : state)
        if (v.first)
            add(1, 1, q, v.second, q, {e.first, e.second});
    dfs(1, 1, q);
}
