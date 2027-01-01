#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
struct point
{
    int x, num;
    long long h, f, l, r, best;
};
struct cluster
{
    int k;
    long long d;
    point p[2];
} a[N * 2];
int fa[N * 2], ch[N * 2][2], w[N * 2], st[N * 2], top, tot;
map<int, int> g[N];
bool tag[N];

int alloc()
{
    int x = top ? st[top--] : ++tot;
    fa[x] = 0;
    return x;
}

bool keep(int x, int num)
{
    return tag[x] || num < (int)g[x].size();
}

void leaf(int x)
{
    cluster &c = a[x];
    c.k = 0;
    for (int u : ch[x])
        if (keep(u, 1))
            c.p[c.k++] = {u, 1, 0, w[x], -1, -1, -1};
    c.d = c.k == 2 ? w[x] : 0;
    if (c.k == 1)
        c.p[0].h = w[x];
}

// i,j 分别是两簇公共点的下标。
bool meet(int x, int y, int &i, int &j)
{
    for (i = 0; i < a[x].k; ++i)
        for (j = 0; j < a[y].k; ++j)
            if (a[x].p[i].x == a[y].p[j].x)
                return true;
    return false;
}

bool ok(int x, int y)
{
    int i, j;
    if (!meet(x, y, i, j))
        return false;
    point &u = a[x].p[i], &v = a[y].p[j];
    return a[x].k + a[y].k <= 3 || !keep(u.x, u.num + v.num);
}

// 从 x 出发，先走长度 d 到公共点，再接下一段。y,z 分属前后两簇。
point compress(point x, point y, point z, long long d, long long h)
{
    x.f = max(x.f, d + z.f);
    x.l = max(x.l, d + max(2 * h, z.l));
    x.r = max(x.r, d + max(3 * h, z.r));
    x.best = max(x.best, z.best);
    if (y.l >= 0)
        x.best = max(x.best, y.l + max(3 * h, z.r));
    if (z.r >= 0)
        x.best = max(x.best, 2 * h + z.r);
    return x;
}

void up(int t)
{
    int x = ch[t][0], y = ch[t][1], i, j;
    if (a[x].k < a[y].k)
        swap(x, y);
    meet(x, y, i, j);
    cluster &c = a[t];
    point u = a[x].p[i], v = a[y].p[j];
    u.num += v.num;
    u.h = max(u.h, v.h);
    c.d = 0;
    if (a[y].k == 2)
    {
        c.k = 2;
        c.d = a[x].d + a[y].d;
        c.p[0] = compress(a[x].p[i ^ 1], u, v, a[x].d, u.h);
        c.p[1] = compress(a[y].p[j ^ 1], v, u, a[y].d, u.h);
    }
    else if (a[x].k == 2)
    {
        // rake 后若只剩一个边界，整条旧路径也成了支路。
        point s = a[x].p[i ^ 1];
        s.f = max(s.f, a[x].d + v.f);
        u.f = max(u.f, v.f);
        if (keep(u.x, u.num))
        {
            c.k = 2;
            c.d = a[x].d;
            c.p[0] = s;
            c.p[1] = u;
        }
        else
        {
            c.k = 1;
            s.h = s.f;
            c.p[0] = s;
        }
    }
    else
    {
        c.k = keep(u.x, u.num);
        u.f = u.h;
        c.p[0] = u;
    }
}

void join(int t, int x, int y)
{
    ch[t][0] = x;
    ch[t][1] = y;
    w[t] = 0;
    fa[x] = fa[y] = t;
    up(t);
}

int other(int x)
{
    return ch[fa[x]][ch[fa[x]][0] == x];
}

int step(int x)
{
    for (int i = 1; i <= 4 && fa[fa[x]]; ++i, x = fa[x])
    {
        int p = fa[x], q = fa[p], r = fa[q];
        int u = other(x), v = other(p);
        if (ok(u, v))
        {
            join(p, u, v);
            join(q, x, p);
            return q;
        }
        if (i <= 3 && r && ok(x, v) && ok(u, other(q)))
        {
            int z = other(q);
            join(p, x, v);
            join(q, u, z);
            join(r, p, q);
            return r;
        }
    }
    return 0;
}

void splay(int x)
{
    while (int y = step(x))
        step(y);
}

int mark(int u, bool b)
{
    if (g[u].empty())
    {
        tag[u] = b;
        return 0;
    }
    int x = g[u].begin()->second;
    splay(x);
    int p = fa[x], q = fa[p];
    if (b && q && a[p].k == 2 && a[p].p[0].x != u && a[p].p[1].x != u)
    {
        // p 已藏住 u 且另有两个边界。另两支不能相并，故 z 只能接在 x 上。
        int y = other(x), z = other(p);
        join(p, x, z);
        join(q, p, y);
    }
    tag[u] = b;
    leaf(x);
    while (fa[x])
    {
        x = fa[x];
        up(x);
    }
    return x;
}

void link(int u, int v, int d)
{
    int x = mark(u, 1), y = mark(v, 1), e = alloc();
    tag[u] = tag[v] = 0;
    g[u][v] = g[v][u] = e;
    ch[e][0] = u;
    ch[e][1] = v;
    w[e] = d;
    leaf(e);
    if (x)
    {
        int p = alloc();
        join(p, x, e);
        e = p;
    }
    if (y)
        join(alloc(), e, y);
}

void cut(int u, int v)
{
    int x = g[u][v];
    splay(x);
    while (fa[x])
    {
        fa[other(x)] = 0;
        st[++top] = x;
        x = fa[x];
    }
    st[++top] = x;
    g[u].erase(v);
    g[v].erase(u);
    tag[u] = tag[v] = 1;
    mark(u, 0);
    mark(v, 0);
}

long long query(int u, int v)
{
    mark(u, 1);
    int t = mark(v, 1);
    int i = a[t].p[0].x != u;
    point x = a[t].p[i], y = a[t].p[i ^ 1];
    long long ans = max(x.best, 2 * x.h + a[t].d + 3 * y.h);
    if (x.r >= 0)
        ans = max(ans, 2 * x.h + x.r);
    if (y.l >= 0)
        ans = max(ans, y.l + 3 * y.h);
    mark(v, 0);
    mark(u, 0);
    return ans;
}

int main()
{
    int n, q;
    long long s = 0;
    cin >> n >> q;
    while (q--)
    {
        int op, x, y, d;
        cin >> op >> x >> y;
        x = (x - 1 + s) % n + 1;
        y = (y - 1 + s) % n + 1;
        if (op == 1)
        {
            cin >> d;
            link(x, y, d);
        }
        else if (op == 2)
            cut(x, y);
        else
        {
            s = query(x, y);
            cout << s << '\n';
        }
    }
}
