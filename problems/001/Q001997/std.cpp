#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
const int mod = 1000000007;
int p[N], lp[N], tot;
void sieve(int n)
{
    for (int i = 2; i <= n; ++i)
    {
        if (!lp[i])
        {
            lp[i] = i;
            p[++tot] = i;
        }
        for (int j = 1; j <= tot && p[j] <= lp[i] && p[j] <= n / i; ++j)
            lp[i * p[j]] = p[j];
    }
}
int a[200010], rem[N];
int main()
{
    int n, k, v = 0;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        v = max(v, a[i]);
    }
    sieve(v);
    int bad = 0, cnt = 0, ways = 1;
    for (int i = 1; i <= n; ++i)
    {
        for (int x = a[i]; x > 1; x /= lp[x])
        {
            int d = lp[x];
            bad -= rem[d] != 0;
            rem[d] = (rem[d] + 1) % k;
            bad += rem[d] != 0;
        }
        if (!bad)
        {
            ++cnt;
            if (i < n)
                ways = 2 * ways % mod;
        }
    }
    if (bad)
        cout << "0 0";
    else
        cout << cnt << ' ' << ways;
}
