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
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long n, m;
        int p, x, y;
        scanf("%lld%lld%d", &n, &m, &p);
        fib(gcd(n, m), p, x, y);
        printf("%d\n", x);
    }
}
