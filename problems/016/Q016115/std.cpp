#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010, mod = 1000000007;
int h[N], p[N], e[N];
int main()
{
    int m, n = 0;
    cin >> m;
    for (int i = 1; i <= m; ++i)
    {
        int c;
        cin >> c;
        ++h[c];
        n += c;
    }
    for (int i = n; i >= 1; --i)
        h[i] += h[i + 1];
    for (int i = 2; i <= n; ++i)
    {
        if (!p[i])
        {
            for (int j = i; j <= n; j += i)
            {
                if (!p[j])
                    p[j] = i;
            }
        }
        int x = i;
        while (x > 1)
        {
            e[p[x]] += 1 - h[i];
            x /= p[x];
        }
    }
    ll cnt = 1, sum = 1;
    for (int i = 2; i <= n; ++i)
    {
        if (e[i] < 2)
            continue;
        int k = e[i] / 2;
        cnt = cnt * (k + 1) % mod;
        ll v = 1, s = 1, d = 1LL * i * i % mod;
        for (int j = 1; j <= k; ++j)
        {
            v = v * d % mod;
            s = (s + v) % mod;
        }
        sum = sum * s % mod;
    }
    cout << cnt << " " << sum;
}
