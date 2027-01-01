#include <bits/stdc++.h>
using namespace std;
const int N = 800010, mod = 998244353;
long long s[N], t[N], mul[N], add[N];
void up(int x)
{
    s[x] = (s[x * 2] + s[x * 2 + 1]) % mod;
    t[x] = (t[x * 2] + t[x * 2 + 1]) % mod;
}
void build(int x, int l, int r)
{
    mul[x] = 1;
    if (l == r)
    {
        cin >> s[x];
        s[x] %= mod;
        t[x] = s[x] * s[x] % mod;
        return;
    }
    int mid = (l + r) / 2;
    build(x * 2, l, mid);
    build(x * 2 + 1, mid + 1, r);
    up(x);
}
void put(int x, int len, long long a, long long b)
{
    t[x] = (a * a % mod * t[x] + 2 * a * b % mod * s[x] + b * b % mod * len) % mod;
    s[x] = (a * s[x] + b * len) % mod;
    mul[x] = a * mul[x] % mod;
    add[x] = (a * add[x] + b) % mod;
}
int L, R, a, b, op;
long long work(int x, int l, int r)
{
    if (L <= l && r <= R)
    {
        if (op == 1)
            put(x, r - l + 1, a, b);
        return t[x];
    }
    int mid = (l + r) / 2;
    if (mul[x] != 1 || add[x])
    {
        put(x * 2, mid - l + 1, mul[x], add[x]);
        put(x * 2 + 1, r - mid, mul[x], add[x]);
        mul[x] = 1;
        add[x] = 0;
    }
    long long ans = 0;
    if (L <= mid)
        ans += work(x * 2, l, mid);
    if (R > mid)
        ans += work(x * 2 + 1, mid + 1, r);
    up(x);
    return ans % mod;
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(1, 1, n);
    while (q--)
    {
        cin >> op >> L >> R;
        if (op == 1)
            cin >> a >> b;
        long long ans = work(1, 1, n);
        if (op == 2)
            printf("%lld\n", ans);
    }
}
