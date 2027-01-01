#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
long long power(long long x, long long k)
{
    long long ans = 1;
    while (k)
    {
        if (k & 1)
            ans = ans * x % mod;
        x = x * x % mod;
        k >>= 1;
    }
    return ans;
}
int d[N];
int main()
{
    int n, m;
    long long k;
    cin >> n >> m >> k;
    for (int i = 1; i <= m; ++i)
    {
        int l, r;
        cin >> l >> r;
        ++d[l];
        --d[r + 1];
    }
    long long total = power(m, k), ans = 0;
    int c = 0;
    for (int i = 1; i <= n; ++i)
    {
        c += d[i];
        ans = (ans + total - power(m - c, k) + mod) % mod;
    }
    cout << ans;
}
