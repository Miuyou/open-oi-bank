#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
int n, m, fa[N], sz[N];
int get(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = get(fa[x]);
}
bool join(int x, int y)
{
    x = get(x);
    y = get(y);
    if (x == y)
        return false;
    if (sz[x] < sz[y])
        swap(x, y);
    fa[y] = x;
    sz[x] += sz[y];
    return true;
}
void init(int len)
{
    for (int i = 1; i <= len; ++i)
        fa[i] = i, sz[i] = 1;
}

struct edge
{
    int x, y, w;
} a[N];
bool cmp(edge x, edge y)
{
    return x.w < y.w;
}
void read()
{
    scanf("%d%d", &n, &m);
    init(n);
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d%d", &a[i].x, &a[i].y, &a[i].w);
    }
    sort(a + 1, a + m + 1, cmp);
}

const int mod = 998244353;
long long f[260][260];
int id[N];
vector<int> b[260];
long long power(long long x)
{
    long long y = 1;
    for (int k = mod - 2; k; k >>= 1)
    {
        if (k & 1)
            y = y * x % mod;
        x = x * x % mod;
    }
    return y;
}
long long det(int len)
{
    long long ans = 1;
    for (int i = 1; i <= len; ++i)
    {
        int p = i;
        while (p <= len && !f[p][i])
            ++p;
        if (p > len)
            return 0;
        if (p != i)
        {
            swap(f[p], f[i]);
            ans = -ans;
        }
        ans = ans * f[i][i] % mod;
        long long inv = power(f[i][i]);
        for (int j = i + 1; j <= len; ++j)
            if (f[j][i])
            {
                long long t = f[j][i] * inv % mod;
                for (int k = i; k <= len; ++k)
                    f[j][k] = (f[j][k] - f[i][k] * t) % mod;
            }
    }
    return (ans + mod) % mod;
}
int main()
{
    read();
    long long sum = 0, ans = 1;
    for (int l = 1, r; l <= m; l = r)
    {
        r = l;
        while (r <= m && a[r].w == a[l].w)
        {
            auto &t = a[r++];
            t.x = get(t.x);
            t.y = get(t.y);
        }
        for (int i = l; i < r; ++i)
            if (join(a[i].x, a[i].y))
                sum += a[i].w;
        vector<int> roots;
        for (int i = l; i < r; ++i)
            if (a[i].x != a[i].y)
            {
                int x = get(a[i].x);
                if (b[x].empty())
                    roots.push_back(x);
                b[x].push_back(i);
            }
        for (int x : roots)
        {
            int cnt = 0;
            for (int i : b[x])
                for (int y : {a[i].x, a[i].y})
                    if (!id[y])
                    {
                        id[y] = ++cnt;
                        for (int j = 1; j <= cnt; ++j)
                            f[cnt][j] = f[j][cnt] = 0;
                    }
            for (int i : b[x])
            {
                int u = id[a[i].x], v = id[a[i].y];
                ++f[u][u];
                ++f[v][v];
                --f[u][v];
                --f[v][u];
            }
            ans = ans * det(cnt - 1) % mod;
            for (int i : b[x])
                id[a[i].x] = id[a[i].y] = 0;
            b[x].clear();
        }
    }
    cout << sum << " " << ans;
}
