#include <bits/stdc++.h>
using namespace std;
const int N = 12000 + 10;
const int M = 5400000 + 10;
const int V = 1 << 15;
int n, tot, rt[N], ch[M][2], a[N];
int cnt[M];
int roots[64], sgn[64], t;
void update(int &p, int l, int r, int v, int d)
{
    if (!p)
        p = ++tot;
    cnt[p] += d;
    if (l == r)
        return;
    int m = (l + r) / 2;
    if (v <= m)
        update(ch[p][0], l, m, v, d);
    else
        update(ch[p][1], m + 1, r, v, d);
}
void add(int x, int v, int d)
{
    for (int i = x; i <= n; i += i & -i)
        update(rt[i], 0, V - 1, v, d);
}
void take(int x, int k)
{
    for (int i = x; i; i -= i & -i)
    {
        roots[++t] = rt[i];
        sgn[t] = k;
    }
}
void init(int l, int r)
{
    t = 0;
    take(r, 1);
    take(l - 1, -1);
}
int countSide(int d)
{
    int s = 0;
    for (int i = 1; i <= t; ++i)
        s += sgn[i] * cnt[ch[roots[i]][d]];
    return s;
}
void down(int d)
{
    for (int i = 1; i <= t; ++i)
        roots[i] = ch[roots[i]][d];
}
int kth(int k)
{
    int l = 0, r = V - 1;
    while (l < r)
    {
        int m = (l + r) / 2;
        int c = countSide(0);
        if (k <= c)
        {
            down(0);
            r = m;
        }
        else
        {
            k -= c;
            down(1);
            l = m + 1;
        }
    }
    return l;
}
vector<int> e[N];
int in[N], out[N], dep[N], fa[N][15], tim;
void dfs(int u)
{
    in[u] = ++tim;
    add(tim, a[u], 1);
    for (int v : e[u])
    {
        fa[v][0] = u;
        dep[v] = dep[u] + 1;
        for (int j = 1; j < 15; ++j)
            fa[v][j] = fa[fa[v][j - 1]][j - 1];
        dfs(v);
    }
    out[u] = tim;
}
void selectGroup(int x, int s)
{
    if (x == s)
    {
        init(1, n);
        return;
    }
    if (in[s] < in[x] || in[s] > out[x])
    {
        init(in[x], out[x]);
        return;
    }
    int y = s;
    for (int i = 14; i >= 0; --i)
        if (dep[fa[y][i]] > dep[x])
            y = fa[y][i];
    t = 0;
    take(n, 1);
    take(out[y], -1);
    take(in[y] - 1, 1);
}
int main()
{
    int q, last = 0, s = 1;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 2; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        e[x].push_back(i);
    }
    dfs(1);
    while (q--)
    {
        int op, x, y;
        scanf("%d%d", &op, &x);
        x ^= last;
        if (op == 3)
        {
            s = x;
            continue;
        }
        scanf("%d", &y);
        y ^= last;
        if (op == 1)
        {
            add(in[x], a[x], -1);
            a[x] = y;
            add(in[x], a[x], 1);
        }
        else
        {
            selectGroup(x, s);
            int size = 0;
            for (int i = 1; i <= t; ++i)
                size += sgn[i] * cnt[roots[i]];
            last = size < y ? 0 : kth(y);
            printf("%d\n", last);
        }
    }
}
