#include <bits/stdc++.h>
using namespace std;
int f[500010], c[500010];
int main()
{
    int n, m, t;
    cin >> n >> m >> t;
    long long ans = 0;
    c[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        f[i] = ((f[i - 1] + x - t) % m + m) % m;
        if (i >= m)
            --c[f[i - m]];
        ans += c[f[i]]++;
    }
    cout << ans;
}
