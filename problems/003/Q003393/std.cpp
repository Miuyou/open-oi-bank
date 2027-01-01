#include <bits/stdc++.h>
using namespace std;
int d, a[20];
long long f[20][2];
long long dfs(int i, bool lim, bool start)
{
    if (!i)
        return start || d != 0;
    if (!lim && f[i][start] != -1)
        return f[i][start];
    int hi = lim ? a[i] : 9;
    long long ans = 0;
    for (int j = 0; j <= hi; ++j)
    {
        bool next = start || j != 0;
        if (next && j == d)
            continue;
        ans += dfs(i - 1, lim && j == hi, next);
    }
    if (!lim)
        f[i][start] = ans;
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
    memset(f, -1, sizeof f);
    return dfs(m, 1, 0);
}
int main()
{
    long long l, r;
    cin >> l >> r >> d;
    cout << calc(r) - calc(l - 1);
}
