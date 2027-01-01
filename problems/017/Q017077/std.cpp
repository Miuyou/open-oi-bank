#include <bits/stdc++.h>
using namespace std;
int d[2][40];
long long s[2][40];
int main()
{
    int n, m = 0;
    cin >> n;
    long long ans = LLONG_MIN;
    for (int i = 1; i <= n; ++i)
    {
        int a, w, t = i % 2, k = 1;
        cin >> a >> w;
        d[t][1] = a;
        s[t][1] = w;
        for (int j = 1; j <= m; ++j)
        {
            int x = gcd(d[1 - t][j], a);
            long long v = s[1 - t][j] + w;
            if (x == d[t][k])
                s[t][k] = max(s[t][k], v);
            else
            {
                d[t][++k] = x;
                s[t][k] = v;
            }
        }
        m = k;
        for (int j = 1; j <= m; ++j)
            ans = max(ans, s[t][j] * d[t][j]);
    }
    cout << ans;
}
