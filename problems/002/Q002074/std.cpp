#include <bits/stdc++.h>
using namespace std;
void fib(long long n, int m, int &a, int &b)
{
    if (!n)
    {
        a = 0;
        b = 1 % m;
        return;
    }
    int x, y;
    fib(n / 2, m, x, y);
    int u = 1LL * x * (2LL * y - x + m) % m;
    int v = (1LL * x * x + 1LL * y * y) % m;
    if (n & 1)
    {
        a = v;
        b = (u + v) % m;
    }
    else
    {
        a = u;
        b = v;
    }
}
int sum(long long n, int m)
{
    if (n < 0)
        return 0;
    int a, b;
    fib(n, m, a, b);
    return 1LL * a * b % m;
}
int main()
{
    int q;
    scanf("%d", &q);
    while (q--)
    {
        long long l, r;
        int m;
        scanf("%lld%lld%d", &l, &r, &m);
        printf("%d\n", (sum(r, m) - sum(l - 1, m) + m) % m);
    }
}
