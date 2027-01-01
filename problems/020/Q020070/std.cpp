#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 50010, K = 6, mod = 998244353;
int n, q, k, c[N][K];
struct Node
{
    ll sum, b[K];
    int len, w[K];
} t[N * 4];
void init(int p, ll x, ll y)
{
    t[p].sum = x;
    t[p].len = 1;
    t[p].b[1] = y;
    t[p].w[1] = 1;
}
void pull(int p)
{
    Node &z = t[p];
    const Node &l = t[p * 2], &r = t[p * 2 + 1];
    z.sum = l.sum + r.sum;
    z.len = l.len + r.len;
    for (int j = 1; j <= min(k, z.len); ++j)
    {
        z.b[j] = LLONG_MIN;
        z.w[j] = 0;
        for (int u = max(0, j - l.len); u <= min(j, r.len); ++u)
        {
            ll score = u ? r.b[u] : l.b[j] + r.sum;
            int ways = u ? 1LL * c[l.len][j - u] * r.w[u] % mod : l.w[j];
            if (score > z.b[j])
            {
                z.b[j] = score;
                z.w[j] = ways;
            }
            else if (score == z.b[j])
            {
                z.w[j] = (z.w[j] + ways) % mod;
            }
        }
    }
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        ll x, y;
        cin >> x >> y;
        init(p, x, y);
        return;
    }
    int m = (l + r) / 2;
    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);
    pull(p);
}
void change(int p, int l, int r, int i, ll x, ll y)
{
    if (l == r)
    {
        init(p, x, y);
        return;
    }
    int m = (l + r) / 2;
    if (i <= m)
        change(p * 2, l, m, i, x, y);
    else
        change(p * 2 + 1, m + 1, r, i, x, y);
    pull(p);
}
int main()
{
    cin >> n >> q >> k;
    c[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        c[i][0] = 1;
        for (int j = 1; j <= k; ++j)
            c[i][j] = (c[i - 1][j] + c[i - 1][j - 1]) % mod;
    }
    build(1, 1, n);
    while (q--)
    {
        int i;
        ll x, y;
        cin >> i >> x >> y;
        change(1, 1, n, i, x, y);
        cout << t[1].b[k] << " " << t[1].w[k] << "\n";
    }
}
