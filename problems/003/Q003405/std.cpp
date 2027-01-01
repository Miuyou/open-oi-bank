#include <bits/stdc++.h>
using namespace std;
int a[20];
long long f[20][10][165];
long long dfs(int i, int h, int s, bool lim)
{
    if (!lim && f[i][h][s] != -1)
        return f[i][h][s];
    long long ans = 0;
    int hi = lim ? a[i] : 9;
    for (int x = 0; x <= hi; ++x)
    {
        if (i == 1)
            ans += (h && h * x == s);
        else if (h)
            ans += dfs(i - 1, h, s + x, lim && x == hi);
        else
            ans += dfs(i - 1, x, 0, lim && x == hi);
    }
    if (!lim)
        f[i][h][s] = ans;
    return ans;
}
long long calc(long long x)
{
    if (x <= 0)
        return 0;
    int n = 0;
    while (x)
    {
        a[++n] = x % 10;
        x /= 10;
    }
    return dfs(n, 0, 0, 1);
}
int main()
{
    long long l, r;
    cin >> l >> r;
    memset(f, -1, sizeof f);
    cout << calc(r) - calc(l - 1);
}
