#include <bits/stdc++.h>
using namespace std;
const int N = 1000010, mod = 998244353;
int n;
long long f[N];
long long power(long long a, int b)
{
    long long ans = 1;
    for (; b; b >>= 1)
    {
        if (b & 1)
            ans = ans * a % mod;
        a = a * a % mod;
    }
    return ans;
}
int main()
{
    scanf("%d", &n);
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
        f[i] = f[i - 1] * i % mod;
    int k = n - 2, cnt = 0;
    long long den = 1;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        if (!x)
        {
            ++cnt;
            continue;
        }
        k -= x - 1;
        if (k < 0)
        {
            cout << 0;
            return 0;
        }
        den = den * f[x - 1] % mod;
    }
    den = den * f[k] % mod;
    cout << f[n - 2] * power(den, mod - 2) % mod * power(cnt, k) % mod;
}
