#include <bits/stdc++.h>
using namespace std;
int a[100010];
long long f[100010];
int main()
{
    int n;
    long long m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    sort(a + 1, a + n + 1);
    long long ans = 0, s = 0, t = 0;
    for (int i = n; i; --i)
    {
        long long x = a[i];
        ans += x * x * (n - i) + 2 * x * s + t;
        int j = lower_bound(a + i + 1, a + n + 1, m - x) - a;
        ans -= 2 * m * (f[j] + x * (n - j + 1)) - m * m * (n - j + 1);
        s += x;
        t += x * x;
        f[i] = s;
    }
    cout << ans;
}
