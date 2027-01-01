#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, L[N], R[N], tot, x[N], y[N], w[N], cnt[N * 4];
long long mn[N * 4], tag[N * 4], base;
vector<int> v[N];
void dfs(int u, int p)
{
    L[u] = ++tot;
    for (int to : v[u])
        if (to != p)
            dfs(to, u);
    R[u] = tot;
}
void build(int p, int l, int r)
{
    cnt[p] = r - l + 1;
    if (l == r)
        return;
    int m = (l + r) / 2;
    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);
}
void add(int p, int l, int r, int a, int b, int d)
{
    if (a <= l && r <= b)
    {
        mn[p] += d;
        tag[p] += d;
        return;
    }
    int m = (l + r) / 2, u = p * 2, t = u + 1;
    if (a <= m)
        add(u, l, m, a, b, d);
    if (b > m)
        add(t, m + 1, r, a, b, d);
    mn[p] = tag[p] + min(mn[u], mn[t]);
    cnt[p] = (mn[u] <= mn[t] ? cnt[u] : 0) + (mn[t] <= mn[u] ? cnt[t] : 0);
}
void change(int i, int d)
{
    int a = x[i], b = y[i];
    if (L[a] < L[b])
        add(1, 1, n, L[b], R[b], d);
    else
    {
        base += d;
        add(1, 1, n, L[a], R[a], -d);
    }
}
int main()
{
    cin >> n >> q;
    for (int i = 1; i < n; ++i)
    {
        cin >> x[i] >> y[i] >> w[i];
        v[x[i]].push_back(y[i]);
        v[y[i]].push_back(x[i]);
    }
    dfs(1, 0);
    build(1, 1, n);
    for (int i = 1; i < n; ++i)
        change(i, w[i]);
    while (q--)
    {
        int t, i;
        cin >> t >> i;
        change(i, -w[i]);
        if (t == 1)
            swap(x[i], y[i]);
        else
            cin >> w[i];
        change(i, w[i]);
        cout << base + mn[1] << ' ' << cnt[1] << '\n';
    }
}
