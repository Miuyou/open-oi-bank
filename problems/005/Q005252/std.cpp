#include <bits/stdc++.h>
using namespace std;
const int N = 400010, inf = 1000000000;
int lo[N], hi[N], sl[N], sh[N], cl[N], ch[N];
long long s[N], t[N];
void up(int p)
{
    int a = p * 2, b = a + 1;
    s[p] = s[a] + s[b];
    t[p] = t[a] + t[b];
    lo[p] = min(lo[a], lo[b]);
    hi[p] = max(hi[a], hi[b]);
    cl[p] = (lo[a] == lo[p] ? cl[a] : 0) + (lo[b] == lo[p] ? cl[b] : 0);
    ch[p] = (hi[a] == hi[p] ? ch[a] : 0) + (hi[b] == hi[p] ? ch[b] : 0);
    sl[p] = min(lo[a] == lo[p] ? sl[a] : lo[a], lo[b] == lo[p] ? sl[b] : lo[b]);
    sh[p] = max(hi[a] == hi[p] ? sh[a] : hi[a], hi[b] == hi[p] ? sh[b] : hi[b]);
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        cin >> s[p];
        lo[p] = hi[p] = s[p];
        sl[p] = inf;
        sh[p] = -inf;
        cl[p] = ch[p] = 1;
        t[p] = s[p] * s[p];
        return;
    }
    int m = (l + r) / 2;
    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);
    up(p);
}
void low(int p, int x)
{
    if (lo[p] >= x)
        return;
    long long d = 1LL * (x - lo[p]) * cl[p];
    s[p] += d;
    t[p] += d * (x + lo[p]);
    if (hi[p] == lo[p])
        hi[p] = x;
    if (sh[p] == lo[p])
        sh[p] = x;
    lo[p] = x;
}
void high(int p, int x)
{
    if (hi[p] <= x)
        return;
    long long d = 1LL * (x - hi[p]) * ch[p];
    s[p] += d;
    t[p] += d * (x + hi[p]);
    if (lo[p] == hi[p])
        lo[p] = x;
    if (sl[p] == hi[p])
        sl[p] = x;
    hi[p] = x;
}
int L, R, x, y;
long long ans, sum;
void work(int p, int l, int r, int op)
{
    if (op == 1 && lo[p] >= x && hi[p] <= y)
        return;
    if (L <= l && r <= R)
    {
        if (op == 2)
        {
            ans += s[p];
            sum += t[p];
            return;
        }
        if (x < sl[p] && y > sh[p] && (x != y || lo[p] == hi[p]))
        {
            low(p, x);
            high(p, y);
            return;
        }
    }
    int m = (l + r) / 2;
    for (int i = p * 2; i <= p * 2 + 1; ++i)
    {
        low(i, lo[p]);
        high(i, hi[p]);
    }
    if (L <= m)
        work(p * 2, l, m, op);
    if (R > m)
        work(p * 2 + 1, m + 1, r, op);
    up(p);
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(1, 1, n);
    while (q--)
    {
        int op;
        cin >> op >> L >> R;
        if (op == 1)
            cin >> x >> y;
        ans = sum = 0;
        work(1, 1, n, op);
        if (op == 2)
            cout << ans << ' ' << sum << '\n';
    }
}
