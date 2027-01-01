#include <bits/stdc++.h>
using namespace std;
const int N = 200010, M = 1000010;
int a[N], core[M], last[M];
bool ok[N];
int main()
{
    int n, m = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        m = max(m, a[i]);
    }
    vector<int> primes;
    core[1] = 1;
    for (int i = 2; i <= m; ++i)
    {
        if (!core[i])
        {
            primes.push_back(i);
            core[i] = i;
        }
        for (int p : primes)
        {
            if (p > m / i)
                break;
            core[i * p] = core[i] % p ? core[i] * p : core[i] / p;
            if (i % p == 0)
                break;
        }
    }
    for (int i = 1; i <= n; ++i)
        last[core[a[i]]] = i;
    int r = 0;
    for (int i = 1; i <= n; ++i)
    {
        r = max(r, last[core[a[i]]]);
        ok[i] = r == i;
    }
    int cnt = 0, ans = n;
    for (int d = 1; d <= n; ++d)
    {
        if (n % d)
            continue;
        bool good = true;
        for (int i = d; i < n; i += d)
        {
            if (!ok[i])
            {
                good = false;
                break;
            }
        }
        if (good)
        {
            ++cnt;
            ans = min(ans, d);
        }
    }
    cout << cnt << " " << ans;
}
