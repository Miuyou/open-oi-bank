#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010, M = 200000;
int freq[N], c[N], prime[N], f[64];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        cin >> a;
        ++freq[a];
    }
    for (int d = 1; d <= M; ++d)
    {
        for (int j = d; j <= M; j += d)
            c[d] += freq[j];
        if (d >= 2 && !prime[d])
        {
            for (int j = d; j <= M; j += d)
            {
                if (!prime[j])
                    prime[j] = d;
            }
        }
    }
    while (q--)
    {
        int x;
        cin >> x;
        if (x == 1)
        {
            cout << 1LL * n * (n - 1) / 2 << "\n";
            continue;
        }
        vector<int> p;
        while (x > 1)
        {
            int d = prime[x];
            p.push_back(d);
            while (x % d == 0)
                x /= d;
        }
        int r = p.size(), lim = 1 << r;
        for (int s = 0; s < lim; ++s)
        {
            int d = 1;
            for (int i = 0; i < r; ++i)
            {
                if (s >> i & 1)
                    d *= p[i];
            }
            f[s] = c[d];
        }
        for (int i = 0; i < r; ++i)
        {
            for (int s = 0; s < lim; ++s)
            {
                if (!(s >> i & 1))
                    f[s] -= f[s | (1 << i)];
            }
        }
        ll ans = 0;
        for (int s = 1; s < lim; s += 2)
            ans += 1LL * f[s] * f[(lim - 1) ^ s];
        cout << ans << "\n";
    }
}
