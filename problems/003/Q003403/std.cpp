#include <bits/stdc++.h>
using namespace std;
int a[20], d, k;
long long f[20][19][2];
long long dfs(int i, int need, bool start, bool lim)
{
    if (need < 0)
        return 0;
    if (!i)
        return need == (!start && d == 0);
    if (!lim && f[i][need][start] != -1)
        return f[i][need][start];
    long long ans = 0;
    int hi = lim ? a[i] : 9;
    for (int x = 0; x <= hi; ++x)
    {
        bool ok = start || x;
        ans += dfs(i - 1, need - (ok && x == d), ok, lim && x == hi);
    }
    if (!lim)
        f[i][need][start] = ans;
    return ans;
}
long long calc(long long n)
{
    if (n < 0)
        return 0;
    int m = 0;
    do
    {
        a[++m] = n % 10;
        n /= 10;
    } while (n);
    return dfs(m, k, 0, 1);
}
int main()
{
    long long l, r;
    cin >> l >> r >> d >> k;
    memset(f, -1, sizeof f);
    cout << calc(r) - calc(l - 1);
}
