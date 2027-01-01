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
        int a, b, c;
        long long k;
        scanf("%d%d%d%lld", &a, &b, &c, &k);
        if (k == 0 || b == c)
            puts("1");
        else if (a % p == 0)
            puts("0");
        else
        {
            int e = (power(b, k, p - 1) - power(c, k, p - 1) + p - 1) % (p - 1);
            printf("%d\n", power(a, e, p));
        }
    }
}
