#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
long long power(long long a, int b)
{
    long long s = 1;
    for (; b; b >>= 1, a = a * a % mod)
        if (b & 1)
            s = s * a % mod;
    return s;
}
const int N = 610;
int n, f[N], sum[N];
string s;
int calc(int t)
{
    int len = 2 * t + 1;
    for (int i = 1; i <= len; ++i)
        f[i] = 1;
    for (char c : s)
    {
        for (int i = 1; i <= len; ++i)
            sum[i] = (sum[i - 1] + f[i]) % mod;
        for (int i = 1; i <= len; ++i)
            f[i] = sum[c == '0' ? i - 1 : len - i];
    }
    int ans = 0;
    for (int i = 1; i <= len; ++i)
        ans = (ans + f[i]) % mod;
    return ans;
}
int main()
{
    long long m;
    cin >> n >> m >> s;
    m %= mod;
    long long ans = 0;
    for (int i = 0; i <= n; ++i)
    {
        long long a = calc(i), b = 1;
        for (int j = 0; j <= n; ++j)
        {
            if (j == i)
                continue;
            a = a * (m - j + mod) % mod;
            b = b * (i - j + mod) % mod;
        }
        ans = (ans + a * power(b, mod - 2)) % mod;
    }
    cout << ans;
}
