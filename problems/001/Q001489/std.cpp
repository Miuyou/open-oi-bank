#include <bits/stdc++.h>
using namespace std;
const long long inf = 4000000000000000000LL;
int x[200010], k, a, b;
long long solve(int p, int w, int l, int r)
{
    if (l == r)
        return a;
    if (w == 1)
        return 1LL * b * (r - l);
    long long ans = r - l <= k ? 1LL * b * (r - l) * w : inf;
    int m = l;
    while (m < r && x[m] < p + w / 2)
        ++m;
    return min(ans, solve(p, w / 2, l, m) + solve(p + w / 2, w / 2, m, r));
}
int main()
{
    int h, n;
    cin >> h >> n >> k >> a >> b;
    for (int i = 0; i < n; ++i)
        scanf("%d", &x[i]);
    sort(x, x + n);
    for (int i = k; i < n; ++i)
    {
        if (x[i] == x[i - k])
        {
            cout << -1 << "\n";
            return 0;
        }
    }
    cout << solve(0, 1 << h, 0, n) << "\n";
}
