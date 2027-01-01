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
        long long h, w;
        int c, m;
        scanf("%lld%lld%d%d", &h, &w, &c, &m);
        long long r = power(c, w, m) - 2LL * power(c - 1, w, m) + power(c - 2, w, m);
        printf("%d\n", power((r % m + m) % m, h, m));
    }
}
