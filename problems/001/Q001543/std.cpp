#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
long long a[N], b[N], low, high;
long long solve(int l, int r)
{
    if (l == r)
        return 0;
    int m = (l + r) / 2;
    long long ans = solve(l, m) + solve(m + 1, r);
    int x = m + 1, y = m + 1;
    for (int i = l; i <= m; ++i)
    {
        while (x <= r && a[x] < a[i] + low)
            x++;
        while (y <= r && a[y] <= a[i] + high)
            y++;
        ans += y - x;
    }
    merge(a + l, a + m + 1, a + m + 1, a + r + 1, b + l);
    copy(b + l, b + r + 1, a + l);
    return ans;
}
int main()
{
    int n;
    cin >> n >> low >> high;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld", &a[i]);
        a[i] += a[i - 1];
    }
    cout << solve(0, n);
}
