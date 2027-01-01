#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int w[N];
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
    int n, q, a, m;
    string s;
    cin >> n >> q >> a >> m >> s;
    int t = phi(m);
    w[n] = 1 % t;
    for (int i = n - 1; i; --i)
        w[i] = 10LL * w[i + 1] % t;
    long long k = 0;
    for (char c : s)
        k = (10 * k + c - '0') % t;
    while (q--)
    {
        int i, d;
        scanf("%d%d", &i, &d);
        k = (k + 1LL * (d - (s[i - 1] - '0')) * w[i]) % t;
        if (k < 0)
            k += t;
        s[i - 1] = '0' + d;
        printf("%d\n", power(a, k, m));
    }
}
