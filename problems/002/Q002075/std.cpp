#include <bits/stdc++.h>
using namespace std;
struct Block
{
    long long a, b, c, d;
};
Block join(Block x, Block y, int m)
{
    return {y.a * x.a % m, (y.a * x.b + y.b) % m,
            (x.c + y.c * x.a) % m, (x.d + y.c * x.b + y.d) % m};
}
int main()
{
    int q;
    scanf("%d", &q);
    while (q--)
    {
        int a, b, x, m;
        long long k;
        scanf("%d%d%d%lld%d", &a, &b, &x, &k, &m);
        Block u = {1 % m, 0, 0, 0}, v = {(a % m + m) % m, (b % m + m) % m, 1 % m, 0};
        while (k)
        {
            if (k & 1)
                u = join(u, v, m);
            v = join(v, v, m);
            k >>= 1;
        }
        printf("%lld %lld\n", (u.a * x + u.b) % m, (u.c * x + u.d) % m);
    }
}
