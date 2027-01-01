#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010, mod = 1000000007;
int n;
ll a[N];
struct Bit
{
    ll c[N];
    void add(int p, ll x)
    {
        for (; p <= n; p += p & -p)
            c[p] = (c[p] + x) % mod;
    }
    ll sum(int p)
    {
        ll s = 0;
        for (; p; p -= p & -p)
            s += c[p];
        return s % mod;
    }
    ll query(int l, int r)
    {
        return (sum(r) - sum(l - 1) + mod) % mod;
    }
};
Bit A, B, C;
void change(int p, ll x)
{
    ll d = (x - a[p] + mod) % mod;
    a[p] = x;
    A.add(p, d);
    B.add(p, d * p % mod);
    C.add(p, d * p % mod * p % mod);
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        ll x;
        cin >> x;
        change(i, x);
    }
    while (q--)
    {
        int t, l, r;
        cin >> t >> l >> r;
        if (t == 1)
            change(l, r);
        else
        {
            ll x = A.query(l, r), y = B.query(l, r), z = C.query(l, r);
            cout << ((x * z - y * y) % mod + mod) % mod << "\n";
        }
    }
}
