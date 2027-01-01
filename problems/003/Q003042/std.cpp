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
int main()
{
    int n, a, m;
    cin >> n >> a >> m;
    int t = phi(m), u = 1, v = 0;
    while (n--)
    {
        int b;
        scanf("%d", &b);
        int x = (u + 1LL * v * b) % t;
        v = (v + 1LL * u * b) % t;
        u = x;
    }
    cout << power(a, v, m);
}
