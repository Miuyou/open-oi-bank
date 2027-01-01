#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
const long long inf = 1LL << 60;
struct node
{
    long long val = inf;
    int cnt = 0;
} tr[N * 4], f[N];
int x[N], old[N];
node join(node a, node b)
{
    if (a.val != b.val)
        return a.val < b.val ? a : b;
    return {a.val, (a.cnt + b.cnt) % mod};
}
void change(int u, int l, int r, int i, node z, bool clear)
{
    if (l == r)
    {
        tr[u] = clear ? node{} : join(tr[u], z);
        return;
    }
    int m = (l + r) / 2;
    if (i <= m)
        change(u * 2, l, m, i, z, clear);
    else
        change(u * 2 + 1, m + 1, r, i, z, clear);
    tr[u] = join(tr[u * 2], tr[u * 2 + 1]);
}
node query(int u, int l, int r, int a, int b)
{
    if (a <= l && r <= b)
        return tr[u];
    int m = (l + r) / 2;
    if (b <= m)
        return query(u * 2, l, m, a, b);
    if (a > m)
        return query(u * 2 + 1, m + 1, r, a, b);
    return join(query(u * 2, l, m, a, b), query(u * 2 + 1, m + 1, r, a, b));
}
int main()
{
    int n, k, s;
    cin >> n >> k >> s;
    int pre = 1;
    old[1] = s;
    change(1, 1, k, s, {0, 1}, 0);
    for (int i = 1; i <= n; ++i)
    {
        int m;
        cin >> m;
        for (int j = 1; j <= m; ++j)
        {
            int l, r, c;
            cin >> l >> r >> x[j] >> c;
            f[j] = query(1, 1, k, l, r);
            if (f[j].val != inf)
                f[j].val += c;
        }
        for (int j = 1; j <= pre; ++j)
            change(1, 1, k, old[j], {}, 1);
        for (int j = 1; j <= m; ++j)
        {
            change(1, 1, k, x[j], f[j], 0);
            old[j] = x[j];
        }
        pre = m;
    }
    if (tr[1].val == inf)
        cout << "-1 0";
    else
        cout << tr[1].val << " " << tr[1].cnt;
}
