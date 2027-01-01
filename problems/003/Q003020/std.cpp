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
int p;
int prefix(long long t)
{
    int u = min((int)(t % p), p - 2);
    return (2 * (t / p) + 1 - power(u + 1, p - 2, p) + p) % p;
}
int main()
{
    int q;
    scanf("%d%d", &p, &q);
    while (q--)
    {
        long long l, r;
        scanf("%lld%lld", &l, &r);
        printf("%d\n", (prefix(r) - prefix(l - 1) + p) % p);
    }
}
