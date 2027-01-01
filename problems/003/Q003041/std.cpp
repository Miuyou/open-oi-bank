#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int m, t, s[N];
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
int get(long long x)
{
    return (x / t % m * s[t] + s[x % t]) % m;
}
int main()
{
    int a, q;
    cin >> a >> m >> q;
    t = phi(m);
    int u = 1, v = a % m, w = 1LL * a * a % m;
    for (int i = 1; i <= t; ++i)
    {
        s[i] = (s[i - 1] + u) % m;
        u = 1LL * u * v % m;
        v = 1LL * v * w % m;
    }
    while (q--)
    {
        long long l, r;
        scanf("%lld%lld", &l, &r);
        printf("%d\n", (get(r + 1) - get(l) + m) % m);
    }
}
