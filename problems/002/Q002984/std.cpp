#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll exgcd(ll a, ll b, ll &x, ll &y)
{
    if (!b)
    {
        x = 1;
        y = 0;
        return a;
    }
    ll g = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return g;
}
bool join(ll &r, ll &p, ll a, ll m)
{
    ll x, y, g = exgcd(p % m, m, x, y);
    ll b = (a - r) % m, d = m / g;
    if (b % g)
        return false;
    ll k = (x * (b / g) % d + d) % d;
    r += p * k;
    p *= d;
    return true;
}
const int N = 100005;
struct Rule
{
    ll r, d;
} f[N * 4];
Rule mergeRule(Rule a, Rule b)
{
    if (!a.d || !b.d || !join(a.r, a.d, b.r, b.d))
        return {0, 0};
    return a;
}
void build(int u, int l, int r)
{
    if (l == r)
    {
        scanf("%lld%lld", &f[u].d, &f[u].r);
        return;
    }
    int m = (l + r) / 2;
    build(u * 2, l, m);
    build(u * 2 + 1, m + 1, r);
    f[u] = mergeRule(f[u * 2], f[u * 2 + 1]);
}
void change(int u, int l, int r, int x, Rule a)
{
    if (l == r)
    {
        f[u] = a;
        return;
    }
    int m = (l + r) / 2;
    if (x <= m)
        change(u * 2, l, m, x, a);
    else
        change(u * 2 + 1, m + 1, r, x, a);
    f[u] = mergeRule(f[u * 2], f[u * 2 + 1]);
}
Rule query(int u, int l, int r, int a, int b)
{
    if (a <= l && r <= b)
        return f[u];
    int m = (l + r) / 2;
    if (b <= m)
        return query(u * 2, l, m, a, b);
    if (a > m)
        return query(u * 2 + 1, m + 1, r, a, b);
    return mergeRule(query(u * 2, l, m, a, b), query(u * 2 + 1, m + 1, r, a, b));
}
int main()
{
    int n, q;
    ll p;
    scanf("%d%lld%d", &n, &p, &q);
    build(1, 1, n);
    while (q--)
    {
        int op, x;
        scanf("%d%d", &op, &x);
        if (op == 1)
        {
            ll m, a;
            scanf("%lld%lld", &m, &a);
            change(1, 1, n, x, {a, m});
        }
        else
        {
            int y;
            scanf("%d", &y);
            Rule h = query(1, 1, n, x, y);
            if (!h.d)
                puts("0 -1");
            else
                printf("%lld %lld\n", p / h.d, h.r);
        }
    }
}
