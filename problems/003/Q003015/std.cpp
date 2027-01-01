#include <bits/stdc++.h>
using namespace std;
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
    int a, p, q;
    scanf("%d%d%d", &a, &p, &q);
    string s;
    cin >> s;
    int m = p - 1, b = 0, t = 1 % m;
    bool zero = true;
    for (char c : s)
    {
        b = (10LL * b + c - '0') % m;
        t = 10LL * t % m;
        if (c != '0')
            zero = false;
    }
    while (q--)
    {
        long long k;
        scanf("%lld", &k);
        if (!k || zero)
            puts("1");
        else if (a % p == 0)
            puts("0");
        else
        {
            int e = 1LL * b * calc(t, k, m).s % m;
            printf("%d\n", power(a, e, p));
        }
    }
}
