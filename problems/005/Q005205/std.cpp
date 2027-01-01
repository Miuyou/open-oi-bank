#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct node
{
    int x, l, r, d;
    bool operator<(const node &a) const
    {
        return x < a.x;
    }
} v[N];
int y[N], cnt[N * 4];
long long mx[N * 4], tag[N * 4];
void build(int p, int l, int r)
{
    cnt[p] = y[r + 1] - y[l];
    if (l == r)
        return;
    int m = (l + r) / 2;
    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);
}
void add(int p, int l, int r, int x, int z, int d)
{
    if (x <= l && r <= z)
    {
        mx[p] += d;
        tag[p] += d;
        return;
    }
    int m = (l + r) / 2, u = p * 2, w = u + 1;
    if (x <= m)
        add(u, l, m, x, z, d);
    if (z > m)
        add(w, m + 1, r, x, z, d);
    mx[p] = tag[p] + max(mx[u], mx[w]);
    cnt[p] = (mx[u] >= mx[w] ? cnt[u] : 0) + (mx[w] >= mx[u] ? cnt[w] : 0);
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int l, r, b, t, w;
        cin >> l >> r >> b >> t >> w;
        v[i] = {l, b, t + 1, w};
        v[i + n] = {r + 1, b, t + 1, -w};
        y[i] = b;
        y[i + n] = t + 1;
    }
    n *= 2;
    sort(v + 1, v + n + 1);
    sort(y + 1, y + n + 1);
    int m = unique(y + 1, y + n + 1) - y - 1;
    build(1, 1, m - 1);
    long long ans = 0, c = 0;
    for (int i = 1; i < n; ++i)
    {
        int l = lower_bound(y + 1, y + m + 1, v[i].l) - y;
        int r = lower_bound(y + 1, y + m + 1, v[i].r) - y;
        add(1, 1, m - 1, l, r - 1, v[i].d);
        if (v[i].x == v[i + 1].x)
            continue;
        if (mx[1] > ans)
        {
            ans = mx[1];
            c = 0;
        }
        if (mx[1] == ans)
            c += 1LL * cnt[1] * (v[i + 1].x - v[i].x);
    }
    cout << ans << ' ' << c;
}
