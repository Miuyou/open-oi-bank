#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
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
int freq[N], rad[N], cnt[N];
long long sum[N];
int main()
{
    int n, v = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        ++freq[x];
        v = max(v, x);
    }
    sieve(v);
    rad[1] = 1;
    long long num = 0, ans = 0;
    for (int x = 1; x <= v; ++x)
    {
        if (x > 1)
        {
            int d = lp[x], y = x / d;
            rad[x] = rad[y] * (y % d ? d : 1);
        }
        int t = rad[x];
        for (int i = 1; i <= freq[x]; ++i)
        {
            num += cnt[t];
            ans += 1LL * cnt[t] * x - sum[t];
            ++cnt[t];
            sum[t] += x;
        }
    }
    cout << num << ' ' << ans;
}
