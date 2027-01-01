#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128_t;

const int N = 100005;
int n, m, head[N], chain[N];
using Point = pair<ll, ll>;
Point a[N], p[N];

ll turn(int i, int j, int k)
{
    auto [x, y] = p[i];
    return (p[j].first - x) * (p[k].second - y) - (p[j].second - y) * (p[k].first - x);
}

ll dis(int i, int j)
{
    ll x = p[i].first - p[j].first, y = p[i].second - p[j].second;
    return x * x + y * y;
}

// i,j,k 逆时针。建图时打破平局，统计时保留共圆。
int circle(int i, int j, int k, int t, bool tie)
{
    ll x = turn(j, k, t), y = turn(k, i, t), z = turn(i, j, t);
    i128 s = (i128)x * dis(i, t) + (i128)y * dis(j, t) + (i128)z * dis(k, t);
    if (s || !tie)
        return (s > 0) - (s < 0);
    int u = min({i, j, k, t});
    ll v = u == i ? x : u == j ? y
                    : u == k   ? z
                               : -turn(i, j, k);
    return (v > 0) - (v < 0);
}

struct Arc
{
    int to, pre, nxt, face;
};
vector<Arc> e(2);
vector<int> spare;

void put(int h, int a, int b, int prev)
{
    e[h] = {b, h, h, 0};
    if (prev)
    {
        int next = e[prev].nxt;
        e[h].pre = prev;
        e[h].nxt = next;
        e[prev].nxt = e[next].pre = h;
    }
    head[a] = h;
}

// 从 a 看插在 l 后面，从 b 看插在 r 前面。
int join(int a, int b, int l, int r)
{
    int h;
    if (spare.empty())
    {
        h = e.size();
        e.resize(h + 2);
    }
    else
    {
        h = spare.back();
        spare.pop_back();
    }
    put(h, a, b, l);
    put(h ^ 1, b, a, e[r].pre);
    return h;
}

void drop(int h)
{
    int u = e[h ^ 1].to, l = e[h].pre, r = e[h].nxt;
    head[u] = l == h ? 0 : l;
    e[l].nxt = r;
    e[r].pre = l;
}

void eraseEdge(int h)
{
    drop(h);
    drop(h ^ 1);
    e[h].to = e[h ^ 1].to = 0;
    spare.push_back(h & ~1);
}

int extreme(int u, int sign)
{
    int best = head[u];
    for (int h = e[best].nxt; h != head[u]; h = e[h].nxt)
    {
        if (turn(u, e[best].to, e[h].to) * sign > 0)
            best = h;
    }
    return best;
}

int step(int h, int side)
{
    return side ? e[h].pre : e[h].nxt;
}

int candidate(int base, int side)
{
    int a = e[base ^ 1].to, b = e[base].to;
    while (true)
    {
        int h = step(base ^ side, side), c = e[h].to;
        if (turn(a, b, c) <= 0)
            return 0;
        int k = step(h, side), d = e[k].to;
        if (turn(a, b, d) <= 0 || circle(a, b, c, d, true) < 0)
            return h;
        eraseEdge(h);
    }
}

void build(int l, int r)
{
    if (l == r)
        return;
    int mid = (l + r) / 2;
    build(l, mid);
    build(mid + 1, r);
    int top = 0;
    for (int i = l; i <= r; ++i)
    {
        while (top >= 2 && turn(chain[top - 1], chain[top], i) < 0)
            --top;
        chain[++top] = i;
    }
    int k = 1;
    while (chain[k + 1] <= mid)
        ++k;
    int a = chain[k], b = chain[k + 1];
    int base = join(a, b, extreme(a, 1), extreme(b, -1));
    while (true)
    {
        int x = candidate(base, 0), y = candidate(base, 1);
        if (!x && !y)
            break;
        a = e[base ^ 1].to;
        b = e[base].to;
        if (y && (!x || circle(a, b, e[x].to, e[y].to, true) > 0))
        {
            base = join(a, e[y].to, base, y ^ 1);
        }
        else
        {
            base = join(e[x].to, b, x ^ 1, base ^ 1);
        }
    }
}

int fa[2 * N], sz[2 * N], vis[2 * N], cnt;
int deg[N], touch[N], corner[N], inf[N];

int root(int u)
{
    return fa[u] == u ? u : fa[u] = root(fa[u]);
}

void unite(int u, int v)
{
    u = root(u);
    v = root(v);
    if (u == v)
        return;
    if (sz[u] < sz[v])
        swap(u, v);
    fa[v] = u;
    sz[u] += sz[v];
}

void collect()
{
    if (m == 1)
        inf[1] = 1;
    int tot = e.size();
    for (int h = 2; h < tot; ++h)
    {
        if (!e[h].to || e[h].face)
            continue;
        int a = e[h ^ 1].to, b = e[h].to, c = e[e[h].nxt].to;
        if (turn(a, b, c) <= 0)
            continue;
        ++cnt;
        fa[cnt] = cnt;
        sz[cnt] = 1;
        int x = e[h ^ 1].pre, y = e[x ^ 1].pre;
        e[h].face = e[x].face = e[y].face = cnt;
    }
    for (int h = 2; h < tot; h += 2)
    {
        if (!e[h].to)
            continue;
        int a = e[h ^ 1].to, b = e[h].to, f = e[h].face, g = e[h ^ 1].face;
        if (!f || !g)
        {
            inf[a] = inf[b] = 1;
        }
        else if (!circle(a, b, e[e[h].nxt].to, e[e[h ^ 1].nxt].to, false))
        {
            unite(f, g);
            continue;
        }
        ++deg[a];
        ++deg[b];
    }
    for (int i = 1; i <= m; ++i)
    {
        int h = head[i];
        if (!h)
            continue;
        do
        {
            int f = root(e[h].face);
            if (f && vis[f] != i)
            {
                vis[f] = i;
                ++corner[i];
                touch[i] += sz[f] - 1;
            }
            h = e[h].nxt;
        } while (h != head[i]);
    }
}

int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i].first >> a[i].second;
        p[i] = a[i];
    }
    sort(p + 1, p + n + 1);
    m = unique(p + 1, p + n + 1) - p - 1;
    build(1, m);
    collect();
    for (int i = 1; i <= n; ++i)
    {
        int j = lower_bound(p + 1, p + m + 1, a[i]) - p;
        cout << deg[j] << " " << touch[j] << " " << corner[j] << " " << inf[j] << "\n";
    }
    return 0;
}
