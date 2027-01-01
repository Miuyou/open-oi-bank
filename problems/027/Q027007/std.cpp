#include <bits/stdc++.h>
using namespace std;
const int N = 160 + 5;
const int M = N * 2;
struct edge
{
    int u, v;
};
int n, c[N][N], a[N], top[N], mate[N];
int base[M], son[M][N], tag[M], vis[M], cnt;
long long h[N], z[M];
bool used[M];
edge pre[M];
vector<int> part[M];
vector<edge> ring[M];

void expose(int b, int x)
{
    base[b] = x;
    if (b <= n)
        return;
    int j = 0;
    while (part[b][j] != son[b][x])
        ++j;
    rotate(part[b].begin(), part[b].begin() + j, part[b].end());
    rotate(ring[b].begin(), ring[b].begin() + j, ring[b].end());
    expose(part[b][0], x);
    for (int i = 1; i < (int)part[b].size(); i += 2)
    {
        auto [u, v] = ring[b][i];
        expose(part[b][i], u);
        expose(part[b][i + 1], v);
        mate[u] = v;
        mate[v] = u;
    }
}

void augment(edge e)
{
    while (true)
    {
        int x = top[e.u], y = top[e.v];
        expose(x, e.u);
        expose(y, e.v);
        mate[e.u] = e.v;
        mate[e.v] = e.u;
        if (!pre[x].u)
            break;
        e = pre[top[pre[x].u]];
    }
}

int parent(int x)
{
    return top[pre[x].u];
}

void shrink(edge e)
{
    int x = top[e.u], y = top[e.v], b = n + 1;
    while (used[b])
        ++b;
    used[b] = 1;
    z[b] = 0;
    part[b].clear();
    ring[b].clear();
    ++cnt;
    for (int i = x; i; i = parent(i))
        vis[i] = cnt;
    int p = y;
    while (vis[p] != cnt)
        p = parent(p);
    for (int i = x; i != p; i = parent(i))
        ring[b].push_back(pre[i]);
    reverse(ring[b].begin(), ring[b].end());
    ring[b].push_back(e);
    for (int i = y; i != p; i = parent(i))
        ring[b].push_back({pre[i].v, pre[i].u});
    for (auto t : ring[b])
    {
        int k = top[t.u];
        part[b].push_back(k);
        tag[k] = 0;
        for (int i = 1; i <= n; ++i)
        {
            if (top[i] == k)
            {
                son[b][i] = k;
                top[i] = b;
            }
        }
    }
    tag[b] = 1;
    base[b] = base[p];
    pre[b] = pre[p];
}

void expand(int b)
{
    for (int i = 1; i <= n; ++i)
        if (top[i] == b)
            top[i] = son[b][i];
    int j = 0, len = part[b].size();
    while (part[b][j] != top[pre[b].v])
        ++j;
    int dir = j % 2 ? 1 : -1, t = -1;
    edge e = pre[b];
    while (true)
    {
        int x = part[b][j];
        tag[x] = t;
        pre[x] = e;
        if (!j)
            break;
        if (dir == 1)
            e = ring[b][j];
        else
        {
            e = ring[b][j - 1];
            swap(e.u, e.v);
        }
        t = -t;
        j = (j + dir) % len;
    }
    tag[b] = 0;
    used[b] = 0;
}

void work(int root)
{
    memset(tag, 0, sizeof tag);
    tag[root] = 1;
    pre[root] = {0, 0};
    while (true)
    {
        long long d = 1LL << 60;
        int b = 0;
        edge e = {0, 0};
        for (int i = n + 1; i <= 2 * n; ++i)
        {
            if (tag[i] == -1 && z[i] / 2 < d)
            {
                d = z[i] / 2;
                b = i;
            }
        }
        for (int i = 1; i <= n; ++i)
        {
            if (tag[top[i]] != 1)
                continue;
            for (int j = 1; j <= n; ++j)
            {
                if (top[i] == top[j] || tag[top[j]] == -1)
                    continue;
                long long w = h[i] + h[j] - 2LL * c[i][j];
                if (tag[top[j]] == 1)
                    w /= 2;
                if (w < d)
                {
                    d = w;
                    b = 0;
                    e = {i, j};
                }
            }
        }
        for (int i = 1; i <= n; ++i)
            h[i] -= tag[top[i]] * d;
        for (int i = n + 1; i <= 2 * n; ++i)
            z[i] += 2 * d * tag[i];
        if (b)
        {
            expand(b);
            continue;
        }
        int y = top[e.v], u = base[y], v = mate[u];
        if (tag[y] == 1)
            shrink(e);
        else if (!v)
        {
            augment(e);
            return;
        }
        else
        {
            tag[y] = -1;
            pre[y] = e;
            tag[top[v]] = 1;
            pre[top[v]] = {u, v};
        }
    }
}

int main()
{
    int m, w = 0;
    long long ans = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        ans += a[i];
    }
    for (int i = 1; i <= m; ++i)
    {
        int x, y, t;
        cin >> x >> y >> t;
        c[x][y] = c[y][x] = max(0, t - a[x] - a[y]);
        w = max(w, c[x][y]);
    }
    if (n % 2)
        ++n;
    for (int i = 1; i <= n; ++i)
    {
        top[i] = base[i] = i;
        h[i] = w;
    }
    for (int i = 1; i <= n; ++i)
        if (!mate[i])
            work(top[i]);
    for (int i = 1; i <= n; ++i)
        if (i < mate[i])
            ans += c[i][mate[i]];
    cout << ans;
}
