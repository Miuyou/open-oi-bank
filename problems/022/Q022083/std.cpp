#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int p[8], b[210];
long long power(long long a, int k)
{
    long long ans = 1;
    while (k)
    {
        if (k & 1)
            ans = ans * a % mod;
        a = a * a % mod;
        k >>= 1;
    }
    return ans;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
        cin >> b[i];
    for (int i = 0; i < n; ++i)
        p[i] = i;
    long long ans = 0;
    int cnt = 0;
    do
    {
        int f[8] = {};
        for (int s = 0; s < (1 << n); ++s)
        {
            bool ok = true;
            int k = 0;
            for (int i = 0; i < n; ++i)
            {
                int x = s >> i & 1;
                if (x != (s >> p[i] & 1))
                    ok = false;
                k += x;
            }
            if (ok)
                ++f[k];
        }
        long long ways = 1;
        for (int i = 1; i <= m; ++i)
            ways = ways * f[b[i]] % mod;
        ans = (ans + ways) % mod;
        ++cnt;
    } while (next_permutation(p, p + n));
    cout << ans * power(cnt, mod - 2) % mod;
}
