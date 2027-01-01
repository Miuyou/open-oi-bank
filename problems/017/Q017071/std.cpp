#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    const long long inf = 1LL << 60;
    long long f = 0, g = -inf, ans = -inf;
    for (int i = 1; i <= n; ++i)
    {
        long long a, c, d;
        cin >> a >> c >> d;
        long long t = max(a - c, g + a);
        g = i == 1 ? -inf : f - 2 * a;
        f = t;
        ans = max(ans, max(f, g) - d);
    }
    cout << ans;
}
