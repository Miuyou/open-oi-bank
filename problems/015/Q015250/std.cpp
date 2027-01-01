#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], s[N];
long long solve(int l, int r)
{
    if (l == r)
        return 0;
    int m = (l + r) / 2;
    long long ans = solve(l, m) + solve(m + 1, r);
    int x = m + 1, y = m + 1;
    s[m] = 0;
    for (int j = m + 1; j <= r; ++j)
    {
        if (a[j] < a[x])
            x = j;
        if (a[j] > a[y])
            y = j;
        s[j] = s[j - 1] + (x < y);
    }
    int u = m + 1, v = m + 1;
    x = y = m;
    for (int i = m; i >= l; --i)
    {
        if (a[i] <= a[x])
            x = i;
        if (a[i] >= a[y])
            y = i;
        while (u <= r && a[u] >= a[x])
            ++u;
        while (v <= r && a[v] <= a[y])
            ++v;
        if (x < y)
            ans += min(u, v) - m - 1;
        ans += max(0, u - v);
        ans += s[r] - s[max(u, v) - 1];
    }
    return ans;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    cout << solve(1, n);
}
