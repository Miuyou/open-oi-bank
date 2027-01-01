#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int n, a[N], c[N];
long long ans = LLONG_MIN;
void work()
{
    const long long inf = 1LL << 60;
    long long f = -inf, g = -inf, best = -inf;
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            ans = max(ans, best + a[i] - c[i]);
        g = max(max(0LL, f) - c[i], g + a[i]);
        f = max(0LL, f) + a[i];
        best = max(best, g);
        ans = max(ans, f);
    }
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> c[i];
    work();
    reverse(a + 1, a + n + 1);
    reverse(c + 1, c + n + 1);
    work();
    cout << ans;
}
