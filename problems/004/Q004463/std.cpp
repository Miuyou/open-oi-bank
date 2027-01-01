#include <bits/stdc++.h>
using namespace std;
int a[200010], h[200010];
long long solve(int l, int r)
{
    if (l == r)
        return a[l] == 1;
    int m = (l + r) / 2;
    long long ans = solve(l, m) + solve(m + 1, r);
    h[m] = a[m];
    h[m + 1] = a[m + 1];
    for (int i = m - 1; i >= l; --i)
        h[i] = max(a[i], h[i + 1]);
    for (int j = m + 2; j <= r; ++j)
        h[j] = max(a[j], h[j - 1]);
    for (int i = l; i <= m; ++i)
    {
        int j = i + h[i] - 1;
        if (m < j && j <= r && h[j] <= h[i])
            ++ans;
    }
    for (int j = m + 1; j <= r; ++j)
    {
        int i = j - h[j] + 1;
        if (l <= i && i <= m && h[i] < h[j])
            ++ans;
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
