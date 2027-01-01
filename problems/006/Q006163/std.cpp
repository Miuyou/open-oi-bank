#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
int n, k, c[4096], pw[200010];
long long a[20];
int main()
{
    long long m;
    cin >> n >> m;
    long long t = m;
    for (long long i = 2; i * i <= t; ++i)
        if (t % i == 0)
        {
            long long p = 1;
            while (t % i == 0)
            {
                t /= i;
                p *= i;
            }
            a[k++] = p;
        }
    if (t > 1)
        a[k++] = t;
    pw[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        pw[i] = pw[i - 1] * 2 % mod;
        long long x;
        cin >> x;
        if (m % x)
            continue;
        int mask = 0;
        for (int j = 0; j < k; ++j)
            if (x % a[j] == 0)
                mask |= 1 << j;
        ++c[mask];
    }
    for (int i = 0; i < k; ++i)
        for (int j = 0; j < (1 << k); ++j)
            if (j >> i & 1)
                c[j] += c[j ^ (1 << i)];
    long long ans = 0;
    for (int i = 0; i < (1 << k); ++i)
    {
        if ((k - __builtin_popcount(i)) % 2)
            ans -= pw[c[i]] - 1;
        else
            ans += pw[c[i]] - 1;
    }
    cout << (ans % mod + mod) % mod;
}
