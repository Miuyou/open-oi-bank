#include <bits/stdc++.h>
using namespace std;
int a[65], b, m;
long long f[65][1 << 10][2];
long long dfs(int i, int s, bool start, bool lim)
{
    if (!i)
        return start && s == m;
    if (!lim && f[i][s][start] != -1)
        return f[i][s][start];
    int hi = lim ? a[i] : b - 1;
    long long ans = 0;
    for (int x = 0; x <= hi; ++x)
    {
        bool ok = start || x;
        int t = ok ? s ^ (1 << x) : s;
        ans += dfs(i - 1, t, ok, lim && x == hi);
    }
    if (!lim)
        f[i][s][start] = ans;
    return ans;
}
int main()
{
    long long n;
    cin >> n >> b >> m;
    int d = 0;
    while (n)
    {
        a[++d] = n % b;
        n /= b;
    }
    memset(f, -1, sizeof f);
    cout << dfs(d, 0, 0, 1);
}
