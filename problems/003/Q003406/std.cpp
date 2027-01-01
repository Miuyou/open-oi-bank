#include <bits/stdc++.h>
using namespace std;
int a[20];
long long f[20][11][11];
long long dfs(int i, int p, int q, bool lim)
{
    if (!i)
        return p != 10;
    if (!lim && f[i][p][q] != -1)
        return f[i][p][q];
    long long ans = 0;
    int hi = lim ? a[i] : 9;
    for (int x = 0; x <= hi; ++x)
    {
        if (!x && p == 10)
            ans += dfs(i - 1, p, q, lim && x == hi);
        else if (x != p && x != q)
            ans += dfs(i - 1, x, p, lim && x == hi);
    }
    if (!lim)
        f[i][p][q] = ans;
    return ans;
}
long long calc(long long n)
{
    int m = 0;
    while (n)
    {
        a[++m] = n % 10;
        n /= 10;
    }
    return dfs(m, 10, 10, 1);
}
int main()
{
    long long l, r;
    cin >> l >> r;
    memset(f, -1, sizeof f);
    cout << calc(r) - calc(l - 1);
}
