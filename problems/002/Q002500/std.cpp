#include <bits/stdc++.h>
using namespace std;
const int N = 5010, mod = 1000000007;
int a[N], u[N], ways[N];
long long f[N];
int main()
{
    int n, q = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        u[i] = u[i - 1] + (a[i] > 0);
        if (a[i] == 0)
            ++q;
    }
    ways[0] = 1;
    long long sum = 0, best = 0;
    int cnt = 1;
    for (int j = 1; j <= n; ++j)
    {
        if (!a[j])
        {
            sum += 1 + u[j];
            --q;
            continue;
        }
        f[j] = -(1LL << 60);
        for (int i = 0; i < j; ++i)
            if (!i || a[i])
            {
                long long v = f[i] + 1LL * (u[j] - u[i]) * q - a[j];
                if (v > f[j])
                {
                    f[j] = v;
                    ways[j] = 0;
                }
                if (v == f[j])
                    ways[j] = (ways[j] + ways[i]) % mod;
            }
        if (f[j] > best)
        {
            best = f[j];
            cnt = 0;
        }
        if (f[j] == best)
            cnt = (cnt + ways[j]) % mod;
    }
    cout << sum - best << " " << cnt;
}
