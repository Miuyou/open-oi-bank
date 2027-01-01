#include <bits/stdc++.h>
using namespace std;
const int N = 4005, mod = 1000000007;
int s[N], a[N], cnt[N];
long long f[N];

int main()
{
    int n, h;
    cin >> n >> h;
    for (int i = 1; i <= n; ++i)
        cin >> s[i] >> a[i];
    cnt[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int len = 0, b = 1;
        f[i] = 1LL << 60;
        for (int j = i; j >= 1; --j)
        {
            len = max(len, s[j]);
            b = max(b, a[j]);
            int w = (len + b - 1) / b * b;
            long long cost = f[j - 1] + h + 1LL * (i - j + 1) * w;
            if (cost < f[i])
            {
                f[i] = cost;
                cnt[i] = cnt[j - 1];
            }
            else if (cost == f[i])
                cnt[i] = (cnt[i] + cnt[j - 1]) % mod;
        }
    }
    cout << f[n] << ' ' << cnt[n];
}
