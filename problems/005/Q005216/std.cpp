#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
long long a[N], b[N], c[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        long long y = 1LL * i * x % mod;
        a[i] = (a[i - 1] + x) % mod;
        b[i] = (b[i - 1] + y) % mod;
        c[i] = (c[i - 1] + y * i) % mod;
    }
    long long z = 0;
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        l = (l + z) % n + 1;
        r = (r + z) % n + 1;
        if (l > r)
            swap(l, r);
        --l;
        z = ((l + r + 1) * (b[r] - b[l]) - (c[r] - c[l]) -
             1LL * l * (r + 1) % mod * (a[r] - a[l])) %
            mod;
        if (z < 0)
            z += mod;
        printf("%lld\n", z);
    }
}
