#include <bits/stdc++.h>
using namespace std;
long long exgcd(long long a, long long b, long long &x, long long &y)
{
    if (!b)
    {
        x = 1;
        y = 0;
        return a;
    }
    long long d = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return d;
}
const int N = 3000010;
int a[N], f[N];
int main()
{
    int n, m;
    cin >> n >> m;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        f[i] = 1LL * f[i - 1] * a[i] % m;
    }
    long long x, y, ans = 0;
    exgcd(f[n], m, x, y);
    x = (x % m + m) % m;
    for (int i = n; i; --i)
    {
        ans = (ans + x * f[i - 1] % m * i) % m;
        x = x * a[i] % m;
    }
    cout << ans;
}
