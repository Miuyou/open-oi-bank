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
    int p, q;
    scanf("%d%d", &p, &q);
    while (q--)
    {
        int a, b, k;
        scanf("%d%d%d", &a, &b, &k);
        int x = power(p - a, k + 1, p), y = power(p - b, k + 1, p);
        int inv = power((b - a + p) % p, p - 2, p);
        printf("%lld\n", 1LL * (x - y + p) * inv % p);
    }
}
