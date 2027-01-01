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
pair<int, int> t[4 * N];
vector<int> pos[N];
pair<int, int> join(pair<int, int> a, pair<int, int> b)
{
    if (a.first == b.first)
        return {a.first, a.second + b.second};
    if (a.second < b.second)
        swap(a, b);
    return {a.first, a.second - b.second};
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        int x;
        cin >> x;
        t[p] = {x, 1};
        pos[x].push_back(l);
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    t[p] = join(t[p * 2], t[p * 2 + 1]);
}
pair<int, int> query(int p, int l, int r, int a, int b)
{
    if (a <= l && r <= b)
        return t[p];
    int mid = (l + r) / 2;
    if (b <= mid)
        return query(p * 2, l, mid, a, b);
    if (a > mid)
        return query(p * 2 + 1, mid + 1, r, a, b);
    return join(query(p * 2, l, mid, a, b), query(p * 2 + 1, mid + 1, r, a, b));
}
int main()
{
    int n, q;
    cin >> n >> q;
    init(n);
    build(1, 1, n);
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        auto [x, v] = query(1, 1, n, l, r);
        int m = r - l + 1, c = 0;
        if (v)
            c = upper_bound(pos[x].begin(), pos[x].end(), r) - lower_bound(pos[x].begin(), pos[x].end(), l);
        if (c * 2 <= m)
            cout << "0 1\n";
        else
            cout << 2 * c - m << " " << C(c, 2 * c - m) << "\n";
    }
}
