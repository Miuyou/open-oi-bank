#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int n, fa[N], d[N], sz[N], son[N], top[N], dfn[N], tim;
vector<int> v[N];
void dfs(int x)
{
    d[x] = d[fa[x]] + 1;
    sz[x] = 1;
    for (int y : v[x])
    {
        dfs(y);
        sz[x] += sz[y];
        if (sz[y] > sz[son[x]])
            son[x] = y;
    }
}
void split(int x, int h)
{
    top[x] = h;
    dfn[x] = ++tim;
    if (son[x])
        split(son[x], h);
    for (int y : v[x])
    {
        if (y != son[x])
            split(y, y);
    }
}
int tag[N * 4], on[N];
long long sum[N * 4];
void apply_add(int p, int len, int w)
{
    tag[p] += w;
    sum[p] += 1LL * len * w;
}
void push(int p, int l, int r)
{
    if (!tag[p])
        return;
    int mid = (l + r) / 2;
    apply_add(p * 2, mid - l + 1, tag[p]);
    apply_add(p * 2 + 1, r - mid, tag[p]);
    tag[p] = 0;
}
void add(int p, int l, int r, int L, int R, int w)
{
    if (L <= l && r <= R)
    {
        apply_add(p, r - l + 1, w);
        return;
    }
    push(p, l, r);
    int mid = (l + r) / 2;
    if (L <= mid)
        add(p * 2, l, mid, L, R, w);
    if (R > mid)
        add(p * 2 + 1, mid + 1, r, L, R, w);
    sum[p] = sum[p * 2] + sum[p * 2 + 1];
}
long long query(int p, int l, int r, int L, int R)
{
    if (L <= l && r <= R)
        return sum[p];
    push(p, l, r);
    int mid = (l + r) / 2;
    long long res = 0;
    if (L <= mid)
        res += query(p * 2, l, mid, L, R);
    if (R > mid)
        res += query(p * 2 + 1, mid + 1, r, L, R);
    return res;
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 2; i <= n; ++i)
    {
        scanf("%d", &fa[i]);
        v[fa[i]].push_back(i);
    }
    dfs(1);
    split(1, 1);
    while (q--)
    {
        int op, x;
        scanf("%d%d", &op, &x);
        if (op == 1)
        {
            on[x] ^= 1;
            int w = on[x] ? 1 : -1;
            while (x)
            {
                add(1, 1, n, dfn[top[x]], dfn[x], w);
                x = fa[top[x]];
            }
        }
        else
        {
            long long ans = 0;
            while (x)
            {
                ans += query(1, 1, n, dfn[top[x]], dfn[x]);
                x = fa[top[x]];
            }
            printf("%lld\n", ans);
        }
    }
}
