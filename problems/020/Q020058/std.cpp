#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int mod = 1000000007;
int main()
{
    int n, k, r, q;
    cin >> n >> k >> r >> q;
    vector<ll> c(n + 1), s(n + 1), sum(n + 1);
    if (r <= k)
    {
        c[r] = s[r] = 1;
        for (int i = r + 1; i <= n; ++i)
        {
            for (int t = i; t >= 1; --t)
                c[t] = (c[t - 1] + (i - 1) * c[t]) % mod;
            c[0] = 0;
        }
        for (int t = 1; t <= n; ++t)
        {
            if (t > r)
            {
                for (int j = min(k, t); j >= 1; --j)
                    s[j] = (s[j - 1] + j * s[j]) % mod;
                s[0] = 0;
            }
            sum[t] = (sum[t - 1] + c[t] * s[k]) % mod;
        }
    }
    while (q--)
    {
        int l, h;
        cin >> l >> h;
        cout << (sum[h] - sum[l - 1] + mod) % mod << "\n";
    }
}
