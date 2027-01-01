#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200000 + 10;
pair<int, int> a[N];
int d[N];
ll s[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &a[i].first, &a[i].second);
    sort(a + 1, a + n + 1);
    auto [l, r] = a[1];
    ll sum = 0;
    int m = 0;
    for (int i = 2; i <= n; ++i)
    {
        if (a[i].first > r)
        {
            sum += r - l;
            d[++m] = a[i].first - r;
            l = a[i].first;
        }
        r = max(r, a[i].second);
    }
    sum += r - l;
    sort(d + 1, d + m + 1);
    for (int i = 1; i <= m; ++i)
        s[i] = s[i - 1] + d[i];
    while (q--)
    {
        int x;
        scanf("%d", &x);
        int k = upper_bound(d + 1, d + m + 1, x) - d - 1;
        printf("%d %lld\n", m + 1 - k, sum + s[k]);
    }
}
