#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
const int N = 40000 + 10;
int t[N], x[N], y[N], p[65];
ull a[N], key[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> t[i] >> x[i] >> y[i];
    for (int i = 1; i <= q; ++i)
        cin >> p[i];
    for (int l = 1; l <= n; l += 64)
    {
        int r = min(n, l + 63);
        for (int i = 1; i <= n; ++i)
        {
            if (t[i] == 0)
                a[i] = 0;
            if (t[i] == 1)
                a[i] = ~0ULL;
            if (t[i] == 2)
                a[i] = a[x[i]] & a[y[i]];
            if (t[i] == 3)
                a[i] = a[x[i]] | a[y[i]];
            if (t[i] == 4)
                a[i] = a[x[i]] ^ a[y[i]];
            if (l <= i && i <= r)
                a[i] ^= 1ULL << (i - l);
        }
        for (int i = l; i <= r; ++i)
        {
            for (int j = 1; j <= q; ++j)
                key[i] = key[i] * 2 + ((a[p[j]] >> (i - l)) & 1);
        }
    }
    sort(key + 1, key + n + 1);
    long long ans = 0;
    for (int l = 1, r; l <= n; l = r)
    {
        r = l + 1;
        while (r <= n && key[r] == key[l])
            ++r;
        ans += 1LL * (r - l) * (r - l - 1) / 2;
    }
    cout << ans << '\n';
}
