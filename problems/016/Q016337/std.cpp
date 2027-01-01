#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
long long power(long long a, int b)
{
    long long s = 1;
    for (; b; b >>= 1, a = a * a % mod)
        if (b & 1)
            s = s * a % mod;
    return s;
}
const int N = 200010;
long long fac[N], inv[N];
void init(int n)
{
    fac[0] = 1;
    for (int i = 1; i <= n; ++i)
        fac[i] = fac[i - 1] * i % mod;
    inv[n] = power(fac[n], mod - 2);
    for (int i = n; i; --i)
        inv[i - 1] = inv[i] * i % mod;
}
long long C(int n, int m)
{
    if (m < 0 || m > n)
        return 0;
    return fac[n] * inv[m] % mod * inv[n - m] % mod;
}
struct node
{
    int bad, x, y, a, b;
    node operator+(node s) const
    {
        return {bad + s.bad, x + s.x, y + s.y, a + s.a, b + s.b};
    }
    node operator-(node s) const
    {
        return {bad - s.bad, x - s.x, y - s.y, a - s.a, b - s.b};
    }
} f[N], t[N];
int n;
node readcol()
{
    char u, v;
    int d;
    cin >> u >> v >> d;
    node s = {};
    int cnt = 0;
    for (int x = 0; x <= 1; ++x)
    {
        int y = x ^ d;
        if (u != '?' && u - '0' != x)
            continue;
        if (v != '?' && v - '0' != y)
            continue;
        ++cnt;
        s.x = x;
        s.y = y;
    }
    if (!cnt)
        return {1, 0, 0, 0, 0};
    if (cnt == 1)
        return s;
    return {0, 0, 0, 1 - d, d};
}
void update(int x)
{
    node v = readcol(), d = v - f[x];
    f[x] = v;
    for (int i = x; i <= n; i += i & -i)
        t[i] = t[i] + d;
}
node get(int x)
{
    node s = {};
    for (; x; x -= x & -x)
        s = s + t[x];
    return s;
}
int main()
{
    int q;
    cin >> n >> q;
    init(n);
    for (int i = 1; i <= n; ++i)
        update(i);
    while (q--)
    {
        int op;
        cin >> op;
        if (op == 1)
        {
            int i;
            cin >> i;
            update(i);
        }
        else
        {
            int l, r, x, y;
            cin >> l >> r >> x >> y;
            node s = get(r) - get(l - 1);
            x -= s.x;
            y -= s.y;
            int z = x + y - s.b;
            if (s.bad || z % 2)
                cout << "0\n";
            else
                cout << C(s.a, z / 2) * C(s.b, x - z / 2) % mod << "\n";
        }
    }
}
