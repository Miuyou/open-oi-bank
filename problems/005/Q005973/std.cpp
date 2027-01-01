#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
int p[N], f[N], tot;
void init(int n)
{
    for (int i = 2; i <= n; ++i)
    {
        if (!f[i])
        {
            f[i] = i;
            p[++tot] = i;
        }
        for (int j = 1; j <= tot && p[j] <= f[i] && i <= n / p[j]; ++j)
            f[i * p[j]] = p[j];
    }
}
int a[N], cnt[N];
long long s[N];
int main()
{
    int n, m;
    cin >> n >> m;
    int t = max(n, m);
    init(t);
    a[1] = 1;
    for (int i = 2; i <= t; ++i)
    {
        int x = i / f[i];
        if (x % f[i] == 0)
            a[i] = a[x / f[i]];
        else
            a[i] = a[x] * f[i];
    }
    for (int i = 1; i <= m; ++i)
    {
        cnt[a[i]]++;
        s[a[i]] += i;
    }
    long long sum = 0, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        sum += cnt[a[i]];
        ans += 1LL * i * cnt[a[i]] + s[a[i]];
        if (i <= m)
        {
            --sum;
            ans -= 2 * i;
        }
    }
    cout << sum << " " << ans;
}
