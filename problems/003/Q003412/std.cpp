#include <bits/stdc++.h>
using namespace std;
int a[20], k;
long long f[20][2][10005];
long long dfs(int i, bool start, int p, bool lim)
{
    if (!i)
        return start && p <= k;
    if (!lim && f[i][start][p] != -1)
        return f[i][start][p];
    long long ans = 0;
    int hi = lim ? a[i] : 9;
    for (int d = 0; d <= hi; ++d)
    {
        bool ok = start || d != 0;
        int q = ok ? min(k + 1, p * d) : 1;
        ans += dfs(i - 1, ok, q, lim && d == hi);
    }
    if (!lim)
        f[i][start][p] = ans;
    return ans;
}
int main()
{
    long long n;
    cin >> n >> k;
    int m = 0;
    while (n)
    {
        a[++m] = n % 10;
        n /= 10;
    }
    memset(f, -1, sizeof f);
    cout << dfs(m, 0, 1, 1);
}
