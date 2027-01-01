#include <bits/stdc++.h>
using namespace std;
int a[200010];
int main()
{
    int n, g = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int d = INT_MAX;
        for (int j = 1; j <= n; ++j)
            d = min(d, gcd(g, a[j]));
        if (d == g)
        {
            ans += 1LL * g * (n - i + 1);
            break;
        }
        ans += d;
        g = d;
    }
    cout << ans;
}
