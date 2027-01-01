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
int n, v, a[200010], cnt[N], kind;
void add(int x, int t)
{
    while (x > 1)
    {
        int d = lp[x];
        if (!cnt[d])
            ++kind;
        cnt[d] += t;
        if (!cnt[d])
            --kind;
        while (x % d == 0)
            x /= d;
    }
}
long long solve(int k)
{
    if (k < 0)
        return 0;
    fill(cnt + 1, cnt + v + 1, 0);
    kind = 0;
    int l = 1;
    long long ans = 0;
    for (int r = 1; r <= n; ++r)
    {
        add(a[r], 1);
        while (kind > k)
            add(a[l++], -1);
        ans += r - l + 1;
    }
    return ans;
}
int main()
{
    int k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        v = max(v, a[i]);
    }
    sieve(v);
    cout << solve(k) - solve(k - 1);
}
