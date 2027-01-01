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
    for (int i = 2; i <= h; ++i)
        if (!g[i])
        {
            for (long long p = i; p <= h; p *= i)
                for (int j = p; j <= h; j += p)
                    ++g[j];
        }
    for (int i = 1; i <= n; ++i)
        s ^= g[a[i]];
    for (int d = 1; d <= h; ++d)
        for (int x = d + d; x <= h; x += d)
            if ((g[x] ^ g[d]) == s)
                ++c[x];
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        ans += c[a[i]];
    cout << ans;
}
