#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
int m, a[N], b[N], f[N], tr[N];
void add(int x, int v)
{
    for (; x <= m; x += x & -x)
        tr[x] = (tr[x] + v) % mod;
}
int get(int x)
{
    int s = 0;
    for (; x; x -= x & -x)
        s = (s + tr[x]) % mod;
    return s;
}
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i], b[i] = a[i];
    sort(b + 1, b + n + 1);
    m = unique(b + 1, b + n + 1) - b - 1;
    for (int i = 1; i <= n; ++i)
    {
        int x = a[i];
        int l = upper_bound(b + 1, b + m + 1, x - k) - b - 1;
        int r = lower_bound(b + 1, b + m + 1, x + k) - b;
        int p = lower_bound(b + 1, b + m + 1, x) - b;
        int z = (get(m) - get(r - 1) + mod) % mod;
        z = (z + get(l) + 1) % mod;
        add(p, (z - f[p] + mod) % mod);
        f[p] = z;
    }
    cout << get(m);
}
