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
        int a, b, d;
        long long t;
        scanf("%d%d%lld%d", &a, &b, &t, &d);
        long long r = 1LL * a * power(10, t - 1, b) % b;
        while (d--)
        {
            r *= 10;
            putchar('0' + r / b);
            r %= b;
        }
        putchar('\n');
    }
}
