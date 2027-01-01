#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
int b[N], c[N];
long long power(long long a, long long exponent)
{
    long long ans = 1;
    for (; exponent; exponent >>= 1)
    {
        if (exponent & 1)
            ans = ans * a % mod;
        a = a * a % mod;
    }
    return ans;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &b[i]);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &c[i]);
    long long inv = power(b[1], mod - 2);
    for (int i = 1; i <= n; ++i)
    {
        long long x = (c[i] + mod) * inv % mod;
        printf("%lld ", x);
        for (int j = 2; j <= n / i; ++j)
            c[i * j] = (c[i * j] - x * b[j]) % mod;
    }
}
