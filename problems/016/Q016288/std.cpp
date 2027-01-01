#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long x[N], h[N];
struct node
{
    long long a, b;
} t[N * 4];
node join(node u, node v)
{
    return {max(u.a, v.a), max(u.b, v.b)};
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        t[p] = {h[l] - x[l], h[l] + x[l]};
        return;
    }
    int m = (l + r) / 2;
    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);
    t[p] = join(t[p * 2], t[p * 2 + 1]);
}
node query(int p, int l, int r, int u, int v)
{
    if (u <= l && r <= v)
        return t[p];
    int m = (l + r) / 2;
    if (v <= m)
        return query(p * 2, l, m, u, v);
    if (u > m)
        return query(p * 2 + 1, m + 1, r, u, v);
    return join(query(p * 2, l, m, u, v), query(p * 2 + 1, m + 1, r, u, v));
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> x[i];
    for (int i = 1; i <= n; ++i)
        cin >> h[i];
    build(1, 1, n);
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        auto [a, b] = query(1, 1, n, l, r);
        int u = l, v = r + 1;
        while (u < v)
        {
            int m = (u + v) / 2;
            if (2 * x[m] >= b - a)
                v = m;
            else
                u = m + 1;
        }
        long long best = LLONG_MAX;
        int id = 0, cnt = 0;
        for (int p = max(l, u - 1); p <= min(r, u); ++p)
        {
            long long d = max(x[p] + a, b - x[p]);
            if (d < best)
            {
                best = d;
                id = p;
                cnt = 1;
            }
            else if (d == best)
                ++cnt;
        }
        cout << best << " " << id << " " << cnt << "\n";
    }
}
