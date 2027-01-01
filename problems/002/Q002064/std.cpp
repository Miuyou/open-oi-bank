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
struct Block
{
    int p, s;
};
Block join(Block x, Block y, int m)
{
    return {(int)(1LL * x.p * y.p % m), (int)((x.s + 1LL * x.p * y.s) % m)};
}
Block calc(int a, long long n, int m)
{
    Block ans = {1 % m, 0}, b = {a % m, 1 % m};
    while (n)
    {
        if (n & 1)
            ans = join(ans, b, m);
        b = join(b, b, m);
        n >>= 1;
    }
    return ans;
}
int main()
{
    int q;
    scanf("%d", &q);
    while (q--)
    {
        int a, m;
        long long b, d, k;
        scanf("%d%lld%lld%lld%d", &a, &b, &d, &k, &m);
        int x = power(a, b, m), p = power(a, d, m);
        printf("%lld\n", 1LL * x * calc(p, k, m).s % m);
    }
}
