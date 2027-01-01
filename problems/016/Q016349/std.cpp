#include <bits/stdc++.h>
using namespace std;
const int N = 100010, H = 21, mod = 998244353;
int a[N], p[N], dep[N], pw[N];
struct basis
{
    int v[H], pos[H];
    void add(int x, int t)
    {
        for (int i = H - 1; i >= 0; --i)
        {
            if (!(x >> i & 1))
                continue;
            if (!v[i])
            {
                v[i] = x;
                pos[i] = t;
                return;
            }
            if (pos[i] < t)
            {
                swap(v[i], x);
                swap(pos[i], t);
            }
            x ^= v[i];
        }
    }
    int count(int x, int l, int k) const
    {
        int r = 0;
        for (int i = H - 1; i >= 0; --i)
        {
            if (pos[i] < l)
                continue;
            ++r;
            if (x >> i & 1)
                x ^= v[i];
        }
        return x ? 0 : pw[k - r];
    }
} b[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 2; i <= n; ++i)
        cin >> p[i];
    pw[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        pw[i] = 2 * pw[i - 1] % mod;
        dep[i] = dep[p[i]] + 1;
        b[i] = b[p[i]];
        b[i].add(a[i] | (1 << 20), dep[i]);
    }
    while (q--)
    {
        int u, k, x, d;
        cin >> u >> k >> x >> d;
        cout << b[u].count(x | (d << 20), dep[u] - k + 1, k) << "\n";
    }
}
