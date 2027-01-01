#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
int p[N], d[N], a[N], f[N][2];
long long s[N], b[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i];
        if (i > 1)
            d[i] = d[p[i]] + 1;
    }
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        a[i] %= 2;
        f[i][a[i]] = 1;
    }
    for (int x = n; x > 1; --x)
    {
        int y = p[x];
        s[d[x]] += f[x][0];
        b[y] += f[x][0];
        for (int t = 0; t < 2; ++t)
            f[y][t ^ a[y]] += f[x][t];
    }
    long long ans = 0;
    for (int x = 2; x <= n; ++x)
        ans = (ans + f[x][1] * (s[d[x]] - b[p[x]])) % mod;
    cout << ans;
}
