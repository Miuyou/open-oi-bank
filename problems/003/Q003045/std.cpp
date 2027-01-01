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
    int n, m, x = 1;
    cin >> n >> m;
    int t = phi(m);
    int k = 1LL * n * (n + 1) / 2 % t;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        scanf("%d", &a);
        x = 1LL * x * a % m;
        if (i < n)
            k = 1LL * k * i % t;
    }
    cout << power(x, k, m);
}
