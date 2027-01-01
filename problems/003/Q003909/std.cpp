#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
pair<int, int> p[N];
int a[N], b[N];
long long solve(int l, int r)
{
    if (l == r)
        return 0;
    int m = (l + r) / 2;
    long long ans = solve(l, m) + solve(m + 1, r);
    int i = l, j = m + 1, k = l;
    while (i <= m && j <= r)
    {
        if (a[i] <= a[j])
            b[k++] = a[i++];
        else
        {
            ans += m - i + 1;
            b[k++] = a[j++];
        }
    }
    while (i <= m)
        b[k++] = a[i++];
    while (j <= r)
        b[k++] = a[j++];
    copy(b + l, b + r + 1, a + l);
    return ans;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &p[i].first, &p[i].second);
    sort(p + 1, p + n + 1);
    for (int i = 1; i <= n; ++i)
        a[i] = p[i].second;
    cout << solve(1, n);
}
