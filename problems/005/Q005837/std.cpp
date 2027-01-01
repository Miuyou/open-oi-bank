#include <bits/stdc++.h>
using namespace std;
long long a[200010];
int main()
{
    int n;
    long long l, r, g = 0, ans = 0;
    cin >> n >> l >> r;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n / 2; ++i)
        g = gcd(g, a[i] - a[n + 1 - i]);
    if (!g)
        ans = r - l + 1;
    for (long long i = 1; i * i <= g; ++i)
        if (g % i == 0)
        {
            ans += l <= i && i <= r;
            long long j = g / i;
            ans += i != j && l <= j && j <= r;
        }
    cout << ans;
}
