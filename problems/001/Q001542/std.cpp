#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int a[N], b[N];
long long solve(int l, int r)
{
    if (l == r)
        return 0;
    int m = (l + r) / 2;
    long long ans = solve(l, m) + solve(m + 1, r);
    int j = m + 1;
    for (int i = l; i <= m; ++i)
    {
        while (j <= r && a[i] > 2LL * a[j])
            j++;
        ans += j - m - 1;
    }
    merge(a + l, a + m + 1, a + m + 1, a + r + 1, b + l);
    copy(b + l, b + r + 1, a + l);
    return ans;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    cout << solve(1, n);
}
