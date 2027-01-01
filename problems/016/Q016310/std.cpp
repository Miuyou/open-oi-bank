#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct edge
{
    int u, v, w;
} e[N];
pair<int, int> ask[N];
int f[N], sz[N], h[N], l[N], ch[N], cl[N], best, ans[N];
long long cnt, num[N];
int find(int x)
{
    if (x == f[x])
        return x;
    return f[x] = find(f[x]);
}
void add(int d, long long k)
{
    if (d > best)
    {
        best = d;
        cnt = k;
    }
    else if (d == best)
        cnt += k;
}
void merge(int x, int y)
{
    x = find(x);
    y = find(y);
    if (x == y)
        return;
    if (sz[x] < sz[y])
        swap(x, y);
    add(h[x] - l[y], 1LL * ch[x] * cl[y]);
    if (h[y] > l[x])
        add(h[y] - l[x], 1LL * ch[y] * cl[x]);
    if (h[x] < h[y])
    {
        h[x] = h[y];
        ch[x] = ch[y];
    }
    else if (h[x] == h[y])
        ch[x] += ch[y];
    if (l[x] > l[y])
    {
        l[x] = l[y];
        cl[x] = cl[y];
    }
    else if (l[x] == l[y])
        cl[x] += cl[y];
    f[y] = x;
    sz[x] += sz[y];
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> h[i];
        l[i] = h[i];
        f[i] = i;
        sz[i] = ch[i] = cl[i] = 1;
    }
    for (int i = 1; i <= m; ++i)
        cin >> e[i].u >> e[i].v >> e[i].w;
    for (int i = 1; i <= q; ++i)
    {
        cin >> ask[i].first;
        ask[i].second = i;
    }
    sort(e + 1, e + m + 1, [](edge x, edge y)
         { return x.w < y.w; });
    sort(ask + 1, ask + q + 1);
    int j = 1;
    for (int i = 1; i <= q; ++i)
    {
        auto [t, k] = ask[i];
        while (j <= m && e[j].w <= t)
        {
            merge(e[j].u, e[j].v);
            ++j;
        }
        ans[k] = best;
        num[k] = cnt;
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << " " << num[i] << "\n";
}
