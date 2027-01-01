#include <bits/stdc++.h>
using namespace std;
long long p[200010], s[200010], a[200010];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i];
        a[i] = lcm(p[i], s[i]);
        ans = max(ans, a[i]);
    }
    long long l = 0, r = 0;
    for (int i = 1; i <= n; ++i)
    {
        int j = n - i + 1;
        l = gcd(l, a[i]);
        r = gcd(r, a[j]);
        if (l != p[i] || r != s[j])
        {
            cout << -1;
            return 0;
        }
    }
    cout << (ans <= m ? ans : -1);
}
