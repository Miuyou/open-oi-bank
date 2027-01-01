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
int solve(int a, int b, long long n, int p)
{
    if (a % p == 0)
        return b % p ? power(b, n, p) : 1;
    int r = n % p;
    bool rev = r > p - r;
    int l = rev ? r : 0, h = rev ? p : r;
    long long v = 1;
    for (int i = l; i < h; ++i)
    {
        int x = (1LL * a * i + b) % p;
        if (x)
            v = v * x % p;
    }
    if (rev)
        v = power(v, p - 2, p);
    if ((n / p + rev) % 2)
        v = p - v;
    return v;
}
int main()
{
    int p, q;
    scanf("%d%d", &p, &q);
    while (q--)
    {
        int a, b;
        long long n;
        scanf("%d%d%lld", &a, &b, &n);
        printf("%d\n", solve(a, b, n, p));
    }
}
