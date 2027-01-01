#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
long long a[N];
int g[N];
int main()
{
    int n, s = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        long long x = a[i];
        while (x > 1)
            x /= 2, ++g[i];
        s ^= g[i];
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int t = s ^ g[i];
        if (t >= g[i])
            continue;
        long long r = a[i] >> t, l = r / 2;
        ans = (ans + r - l) % mod;
    }
    cout << ans;
}
