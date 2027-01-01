#include <bits/stdc++.h>
using namespace std;
int phi(int n)
{
    int ans = n;
    for (int i = 2; i <= n / i; ++i)
    {
        if (n % i)
            continue;
        ans -= ans / i;
        while (n % i == 0)
            n /= i;
    }
    if (n > 1)
        ans -= ans / n;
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
    long long n;
    int a, b, m;
    cin >> n >> a >> b >> m;
    if (n == 1)
    {
        cout << a % m;
        return 0;
    }
    int x, y;
    fib(n - 2, phi(m), x, y);
    cout << 1LL * power(a, x, m) * power(b, y, m) % m;
}
