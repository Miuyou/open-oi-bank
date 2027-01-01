#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int b[N], pre[N], suf[N];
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
    int t = phi(m);
    pre[0] = suf[n + 1] = 1;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &b[i]);
        pre[i] = 1LL * pre[i - 1] * b[i] % t;
    }
    for (int i = n; i >= 1; --i)
        suf[i] = 1LL * suf[i + 1] * b[i] % t;
    for (int i = 1; i <= n; ++i)
    {
        int k = 1LL * pre[i - 1] * suf[i + 1] % t;
        printf("%d%c", power(a, k, m), i == n ? '\n' : ' ');
    }
}
