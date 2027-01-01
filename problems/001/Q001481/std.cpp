#include <bits/stdc++.h>
using namespace std;
int c[500010], w[500010], cnt;
long long sum;
int solve(int l, int r)
{
    if (l == r)
        return c[l];
    int m = (l + r) / 2;
    int x = solve(l, m), y = solve(m + 1, r);
    long long a = 0, b = 0, s = 0;
    for (int i = l; i <= r; ++i)
    {
        s += w[i];
        if (c[i] == x)
            a += w[i];
        if (c[i] == y)
            b += w[i];
    }
    if (2 * max(a, b) <= s)
        return 0;
    ++cnt;
    sum += 2 * max(a, b) - s;
    return a >= b ? x : y;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &c[i], &w[i]);
    solve(1, n);
    cout << cnt << " " << sum;
}
