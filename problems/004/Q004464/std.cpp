#include <bits/stdc++.h>
using namespace std;
int a[200010], cnt[200010];
long long calc(int u, int du, int n, int v, int dv, int m, bool eq)
{
    int j = 0, h = 0;
    long long ans = 0;
    for (int i = 0; i < n; ++i)
    {
        int x = a[u + du * i];
        h = max(h, x);
        while (j < m)
        {
            int t = a[v + dv * j];
            if (t > h || (!eq && t == h))
                break;
            ++cnt[t];
            ++j;
        }
        ans += cnt[h - x];
    }
    for (int i = 0; i < j; ++i)
        cnt[a[v + dv * i]] = 0;
    return ans;
}
long long solve(int l, int r)
{
    if (l == r)
        return 0;
    int m = (l + r) / 2;
    long long ans = solve(l, m) + solve(m + 1, r);
    ans += calc(m, -1, m - l + 1, m + 1, 1, r - m, true);
    ans += calc(m + 1, 1, r - m, m, -1, m - l + 1, false);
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
