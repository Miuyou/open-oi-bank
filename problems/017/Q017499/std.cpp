#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct node
{
    long long sum, pre, suf, best;
} f[N];
int fa[N], sz[N], last[N];
int find(int x)
{
    return fa[x] == x ? x : fa[x] = find(fa[x]);
}
int merge(int x, int y)
{
    node a = f[x], b = f[y], c;
    c.sum = a.sum + b.sum;
    c.pre = max(a.pre, a.sum + b.pre);
    c.suf = max(b.suf, b.sum + a.suf);
    c.best = max({a.best, b.best, a.suf + b.pre});
    int r = last[y];
    if (sz[x] < sz[y])
        swap(x, y);
    fa[y] = x;
    sz[x] += sz[y];
    last[x] = r;
    f[x] = c;
    return x;
}
int main()
{
    int n, q;
    cin >> n >> q;
    long long ans = -(1LL << 60);
    for (int i = 1; i <= n; ++i)
    {
        long long a;
        cin >> a;
        fa[i] = last[i] = i;
        sz[i] = 1;
        f[i] = {a, a, a, a};
        ans = max(ans, a);
    }
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        int x = find(l);
        while (last[x] <= r)
        {
            x = merge(x, find(last[x] + 1));
            ans = max(ans, f[x].best);
        }
        cout << ans << "\n";
    }
}
