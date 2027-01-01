#include <bits/stdc++.h>
using namespace std;
const int N = 2005;
int x[N], y[N];
int main()
{
    int n, m;
    string a, b;
    cin >> n >> m >> a >> b;
    int g = gcd(n, m);
    for (int i = 0; i < n; ++i)
        x[i % g] += a[i] == '1';
    for (int i = 0; i < m; ++i)
        y[i % g] += b[i] == '1';
    long long ans = -1;
    int cnt = 0, pos = 0;
    for (int d = 0; d < g; ++d)
    {
        long long v = 0;
        for (int i = 0; i < g; ++i)
            v += 1LL * x[i] * y[(i + d) % g];
        if (v > ans)
            ans = v, cnt = 1, pos = d;
        else if (v == ans)
            ++cnt;
    }
    cout << ans << ' ' << cnt * (m / g) << ' ' << pos << '\n';
}
