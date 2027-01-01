#include <bits/stdc++.h>
using namespace std;
const int N = 200005, mod = 1000000007;
long long a[N], b[N], f[N];
int cnt[N];

int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    cnt[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        f[i] = f[i - 1] + a[i] * b[i];
        cnt[i] = cnt[i - 1];
        if (i >= 2)
        {
            long long v = f[i - 2] + a[i] * b[i - 1] + a[i - 1] * b[i];
            if (v > f[i])
            {
                f[i] = v;
                cnt[i] = cnt[i - 2];
            }
            else if (v == f[i])
                cnt[i] = (cnt[i] + cnt[i - 2]) % mod;
        }
    }
    cout << f[n] << ' ' << cnt[n];
}
