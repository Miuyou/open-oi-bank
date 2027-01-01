#include <bits/stdc++.h>
using namespace std;
int p[35], v[35], tot;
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
    int b = m, t = m;
    for (int i = 2; i <= b / i; ++i)
    {
        if (b % i)
            continue;
        p[++tot] = i;
        t -= t / i;
        while (b % i == 0)
            b /= i;
    }
    if (b > 1)
    {
        p[++tot] = b;
        t -= t / b;
    }
    for (int i = 1; i <= tot; ++i)
        v[i] = power(p[i], t, m) - 1;
    while (q--)
    {
        long long l, r;
        scanf("%lld%lld", &l, &r);
        long long ans = (r - l + 1) % m;
        for (int i = 1; i <= tot; ++i)
        {
            long long cnt = r / p[i] - l / p[i] + (l % p[i] == 0);
            ans = (ans + cnt % m * v[i]) % m;
        }
        printf("%lld\n", (ans + m) % m);
    }
}
