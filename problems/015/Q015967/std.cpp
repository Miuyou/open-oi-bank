#include <bits/stdc++.h>
using namespace std;
const int N = 100010, mod = 1000000007;
int a[N], f[N];
bool ok[N], bad[N];
int main()
{
    int n, t = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        t += a[i];
    }
    bad[0] = bad[1] = true;
    for (int i = 2; i <= t / i; ++i)
    {
        if (bad[i])
            continue;
        for (int j = i * i; j <= t; j += i)
            bad[j] = true;
    }
    f[a[1]] = 1;
    ok[a[1]] = true;
    for (int i = 2; i <= n; ++i)
    {
        for (int s = t; s >= a[i]; --s)
        {
            if (!ok[s - a[i]])
                continue;
            ok[s] = true;
            f[s] = (f[s] + f[s - a[i]]) % mod;
        }
    }
    int best = t + 1, cnt = 0;
    for (int i = 0; i <= t; ++i)
    {
        if (!ok[i] || bad[i] || bad[t - i])
            continue;
        int v = abs(t - 2 * i);
        if (v < best)
            best = v, cnt = f[i];
        else if (v == best)
            cnt = (cnt + f[i]) % mod;
    }
    if (best > t)
        cout << "-1 0";
    else
        cout << best << " " << cnt;
}
