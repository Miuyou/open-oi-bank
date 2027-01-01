#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], g[N], c[N], h;
int main()
{
    int n, s = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        h = max(h, a[i]);
    }
    for (int i = 2; i <= h; i += 2)
        g[i] = g[i / 2] + 1;
    for (int i = 1; i <= n; ++i)
        s ^= g[a[i]];
    for (int d = 1; d <= h; ++d)
        for (int x = d + d; x <= h; x += d)
            if ((g[x] ^ g[x - d]) == s)
                ++c[x];
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        ans += c[a[i]];
    cout << ans;
}
