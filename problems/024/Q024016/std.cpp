#include <bits/stdc++.h>
using namespace std;
const int N = 200010, P = 998244353;
int a[N], b[N];
long long fac[N], inv[N];
long long power(long long x, int y)
{
    long long ans = 1;
    while (y)
    {
        if (y & 1)
            ans = ans * x % P;
        x = x * x % P;
        y >>= 1;
    }
    return ans;
}
int main()
{
    int n, x = 0, y = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        if (a[i])
            ++x;
    }
    for (int i = 1; i <= n; ++i)
    {
        cin >> b[i];
        if (b[i])
            ++y;
    }
    if (x > y)
    {
        cout << 0;
        return 0;
    }
    sort(a + 1, a + n + 1, greater<int>());
    sort(b + 1, b + n + 1, greater<int>());
    fac[0] = 1;
    for (int i = 1; i <= n; ++i)
        fac[i] = fac[i - 1] * i % P;
    inv[n] = power(fac[n], P - 2);
    for (int i = n; i; --i)
        inv[i - 1] = inv[i] * i % P;
    long long ans = 1;
    for (int l = 1, r; l <= n; l = r)
    {
        r = l + 1;
        while (r <= n && a[r] == a[l])
            ++r;
        ans = ans * fac[r - l] % P;
    }
    for (int l = 1, r; l <= n; l = r)
    {
        r = l + 1;
        while (r <= n && b[r] == b[l])
            ++r;
        ans = ans * fac[r - l] % P;
    }
    for (int l = 1, r; l <= n; l = r)
    {
        r = l + 1;
        while (r <= n && a[r] == a[l] && b[r] == b[l])
            ++r;
        ans = ans * inv[r - l] % P;
    }
    cout << ans;
}
