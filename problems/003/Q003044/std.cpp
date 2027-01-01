#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int pre[N], w[N];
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
    int n, m, q;
    string s;
    cin >> n >> m >> q >> s;
    int t = phi(m);
    w[0] = 1 % t;
    for (int i = 1; i <= n; ++i)
    {
        w[i] = 10LL * w[i - 1] % t;
        pre[i] = (10LL * pre[i - 1] + s[i - 1] - '0') % t;
    }
    while (q--)
    {
        int l, r, a;
        scanf("%d%d%d", &l, &r, &a);
        int k = (pre[r] + t - 1LL * pre[l - 1] * w[r - l + 1] % t) % t;
        printf("%d\n", power(a, k, m));
    }
}
