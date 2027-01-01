#include <bits/stdc++.h>
using namespace std;
long long a[200010], x[200010];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    a[0] = a[n + 1] = 1;
    long long ans = 0;
    for (int i = 1; i <= n + 1; ++i)
    {
        x[i] = lcm(a[i - 1], a[i]);
        if (x[i] > m || (i > 1 && gcd(x[i], x[i - 1]) != a[i - 1]))
        {
            cout << -1;
            return 0;
        }
        ans += x[i];
    }
    cout << ans;
}
