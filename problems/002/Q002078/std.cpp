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
    int q;
    scanf("%d", &q);
    while (q--)
    {
        long long n, k;
        int c, m;
        scanf("%lld%d%lld%d", &n, &c, &k, &m);
        long long g = gcd(n, k), len = n / g;
        long long x = power(c - 1, len, m);
        if (len & 1)
            x -= c - 1;
        else
            x += c - 1;
        printf("%d\n", power((x % m + m) % m, g, m));
    }
}
