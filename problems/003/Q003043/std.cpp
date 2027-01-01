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
    int m, q;
    cin >> m >> q;
    int t = phi(m);
    while (q--)
    {
        int a;
        long long k;
        scanf("%d%lld", &a, &k);
        int x = power(a, k, m);
        int y = 1LL * x * power(a, t, m) % m;
        if (x == y)
            printf("1 %d\n", x);
        else
            printf("2 %d %d\n", min(x, y), max(x, y));
    }
}
