#include <bits/stdc++.h>
using namespace std;
int power(int x, long long k, int m)
{
    int ans = 1 % m;
    x %= m;
    while (k)
    {
        if (k & 1)
            ans = 1LL * ans * x % m;
        x = 1LL * x * x % m;
        k >>= 1;
    }
    return ans;
}
int main()
{
    int n, d;
    scanf("%d%d", &n, &d);
    int m = 1;
    for (int i = 1; i <= d; ++i)
        m *= 10;
    long long u = 0, v = 0, ans = 1;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        long long k;
        scanf("%d%lld", &a, &k);
        while (a % 2 == 0)
            a /= 2, u += k;
        while (a % 5 == 0)
            a /= 5, v += k;
        ans = ans * power(a, k, m) % m;
    }
    long long z = min(u, v);
    ans = ans * power(2, u - z, m) % m;
    ans = ans * power(5, v - z, m) % m;
    printf("%lld %0*lld\n", z, d, ans);
}
