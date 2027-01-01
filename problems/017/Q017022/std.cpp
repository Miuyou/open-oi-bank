#include <bits/stdc++.h>
using namespace std;
const int A = 500000;
const long long inf = 1LL << 60;
long long g[A + 1];
int main()
{
    int n;
    long long d;
    cin >> n >> d;
    fill(g, g + A + 1, -inf);
    long long ans = -inf;
    for (int j = 1; j <= n; ++j)
    {
        int a, w;
        cin >> a >> w;
        long long t = max(0LL, ans);
        if (a * 2 <= A)
            t = max(t, g[a * 2] + d * j);
        if (a % 2 == 0)
            t = max(t, g[a / 2] + d * j);
        t += w;
        ans = max(ans, t);
        g[a] = max(g[a], t - d * j);
    }
    cout << ans;
}
