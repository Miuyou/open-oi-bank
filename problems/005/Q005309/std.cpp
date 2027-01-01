#include <bits/stdc++.h>
using namespace std;
const int N = 200010, M = N * 2;
int n, q, p[N], sz[N], son[N], rt[N], tot;
vector<int> v[N];
int ls[M], rs[M], fa[M], op[M], w[M];
long long a[M], b[M];
long long get(int x)
{
    return max({0LL, a[x], b[x]});
}
void up(int u)
{
    int x = ls[u], y = rs[u];
    if (op[u] == 1)
        a[u] = b[u] = get(x) + get(y);
    if (op[u] == 2)
        a[u] = b[u] = a[x] + get(y);
    if (op[u] == 3)
    {
        // max(a[x],b[x]+max(a[y],b[y]+t))
        a[u] = max(a[x], b[x] + a[y]);
        b[u] = b[x] + b[y];
    }
}
int join(int x, int y, int t)
{
    if (!x || !y)
        return x + y;
    int u = ++tot;
    ls[u] = x;
    rs[u] = y;
    op[u] = t;
    fa[x] = fa[y] = u;
    w[u] = w[x] + w[y];
    up(u);
    return u;
}
int build(vector<int> &id, vector<int> &s, int l, int r, int t)
{
    if (l > r)
        return 0;
    if (l == r)
        return id[l];
    int k = (s[l] + s[r + 1] + 1) / 2;
    int m = lower_bound(s.begin() + l + 1, s.begin() + r + 2, k) - s.begin() - 1;
    int x = build(id, s, l, m - 1, t), y = build(id, s, m + 1, r, t);
    return join(join(x, id[m], t), y, t);
}
int build(vector<int> &id, int t)
{
    if (id.empty())
        return 0;
    vector<int> s(1);
    for (int i : id)
        s.push_back(s.back() + w[i]);
    return build(id, s, 0, (int)id.size() - 1, t);
}
int main()
{
    cin >> n >> q;
    tot = n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        b[i] = a[i];
        sz[i] = w[i] = 1;
    }
    for (int i = 2; i <= n; ++i)
    {
        cin >> p[i];
        v[p[i]].push_back(i);
    }
    for (int i = n; i > 1; --i)
    {
        int x = p[i];
        sz[x] += sz[i];
        if (sz[i] > sz[son[x]])
            son[x] = i;
    }
    for (int i = n; i >= 1; --i)
        if (son[p[i]] != i)
        {
            vector<int> chain;
            for (int x = i; x; x = son[x])
            {
                vector<int> side;
                for (int y : v[x])
                    if (y != son[x])
                        side.push_back(rt[y]);
                chain.push_back(join(x, build(side, 1), 2));
            }
            rt[i] = build(chain, 3);
        }
    while (q--)
    {
        int x, d;
        cin >> x >> d;
        a[x] = b[x] = d;
        for (int u = fa[x]; u; u = fa[u])
            up(u);
        cout << max(a[rt[1]], b[rt[1]]) << '\n';
    }
}
