#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
long long power(long long a, int b)
{
    long long ans = 1;
    for (; b; b >>= 1, a = a * a % mod)
        if (b & 1)
            ans = ans * a % mod;
    return ans;
}
const int N = 400010;
int mask[110], f[30], cnt;
int a[N], b[N], tag[N];
long long t[N];
void up(int x)
{
    a[x] = 1LL * a[x * 2] * a[x * 2 + 1] % mod;
    b[x] = b[x * 2] | b[x * 2 + 1];
}
void build(int x, int l, int r)
{
    t[x] = 1;
    if (l == r)
    {
        cin >> a[x];
        b[x] = mask[a[x]];
        return;
    }
    int mid = (l + r) / 2;
    build(x * 2, l, mid);
    build(x * 2 + 1, mid + 1, r);
    up(x);
}
void put(int x, int len, int v, int w)
{
    a[x] = a[x] * power(v, len) % mod;
    b[x] |= w;
    t[x] = t[x] * v % mod;
    tag[x] |= w;
}
int L, R, k, op, bits;
long long ans;
void work(int x, int l, int r)
{
    if (L <= l && r <= R)
    {
        if (op == 1)
            put(x, r - l + 1, k, mask[k]);
        else
        {
            ans = ans * a[x] % mod;
            bits |= b[x];
        }
        return;
    }
    int mid = (l + r) / 2;
    if (tag[x])
    {
        put(x * 2, mid - l + 1, t[x], tag[x]);
        put(x * 2 + 1, r - mid, t[x], tag[x]);
        t[x] = 1;
        tag[x] = 0;
    }
    if (L <= mid)
        work(x * 2, l, mid);
    if (R > mid)
        work(x * 2 + 1, mid + 1, r);
    up(x);
}
int main()
{
    for (int i = 2; i <= 100; ++i)
        if (!mask[i])
        {
            f[cnt] = (i - 1) * power(i, mod - 2) % mod;
            for (int j = i; j <= 100; j += i)
                mask[j] |= 1 << cnt;
            ++cnt;
        }
    int n, q;
    cin >> n >> q;
    build(1, 1, n);
    while (q--)
    {
        cin >> op >> L >> R;
        if (op == 1)
            cin >> k;
        ans = 1;
        bits = 0;
        work(1, 1, n);
        if (op == 2)
        {
            for (int i = 0; i < cnt; ++i)
                if (bits >> i & 1)
                    ans = ans * f[i] % mod;
            printf("%lld\n", ans);
        }
    }
}
