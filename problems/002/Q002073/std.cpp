#include <bits/stdc++.h>
using namespace std;
struct Block
{
    long long a, b, s;
};
Block join(Block x, Block y, int m)
{
    return {x.a * y.a % m, x.b * y.b % m, (x.s * y.b + x.a * y.s) % m};
}
int main()
{
    int q;
    scanf("%d", &q);
    while (q--)
    {
        long long n;
        int a, b, m;
        scanf("%lld%d%d%d", &n, &a, &b, &m);
        Block ans = {1 % m, 1 % m, 0}, x = {a % m, b % m, 1 % m};
        while (n)
        {
            if (n & 1)
                ans = join(ans, x, m);
            x = join(x, x, m);
            n >>= 1;
        }
        printf("%lld\n", ans.s);
    }
}
