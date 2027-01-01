#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 100000 + 10;
const int inf = 2000000000;
struct node
{
    int l, r, u, v;
};
node f[17][N];
int b[N], mn[17][N], mx[17][N], lg[N];
node merge(node a, node c)
{
    return {min(a.l, c.l), max(a.r, c.r), min(a.u, c.u), max(a.v, c.v)};
}
int choose(int x, int y, int big)
{
    if (!x || !y)
        return x + y;
    if (b[x] == b[y])
        return min(x, y);
    if (big)
        return b[x] > b[y] ? x : y;
    return b[x] < b[y] ? x : y;
}
int get(int l, int r, int big)
{
    if (l > r)
        return 0;
    int k = lg[r - l + 1];
    int *p = big ? mx[k] : mn[k];
    return choose(p[l], p[r - (1 << k) + 1], big);
}
int secondValue(int l, int r, int big)
{
    int p = get(l, r, big);
    return b[choose(get(l, p - 1, big), get(p + 1, r, big), big)];
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        f[0][i] = x < 0 ? node{x, x, inf, -inf} : node{inf, -inf, x, x};
    }
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d", &b[i]);
        mn[0][i] = mx[0][i] = i;
    }
    for (int i = 2; i <= max(n, m); ++i)
        lg[i] = lg[i / 2] + 1;
    for (int k = 1; k <= lg[max(n, m)]; ++k)
    {
        int d = 1 << (k - 1);
        for (int i = 1; i + 2 * d - 1 <= n; ++i)
            f[k][i] = merge(f[k - 1][i], f[k - 1][i + d]);
        for (int i = 1; i + 2 * d - 1 <= m; ++i)
        {
            mn[k][i] = choose(mn[k - 1][i], mn[k - 1][i + d], 0);
            mx[k][i] = choose(mx[k - 1][i], mx[k - 1][i + d], 1);
        }
    }
    while (q--)
    {
        int l, r, u, v;
        scanf("%d%d%d%d", &l, &r, &u, &v);
        int k = lg[r - l + 1];
        node a = merge(f[k][l], f[k][r - (1 << k) + 1]);
        int low = secondValue(u, v, 0), high = secondValue(u, v, 1);
        ll best = LLONG_MIN;
        int pos = 0;
        for (int x : {a.l, a.r, a.u, a.v})
            if (abs(x) != inf)
            {
                ll score = 1LL * x * (x < 0 ? high : low);
                if (score > best || (score == best && x < pos))
                    best = score, pos = x;
            }
        printf("%lld %d\n", best, pos);
    }
}
