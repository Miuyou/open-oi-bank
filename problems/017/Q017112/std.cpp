#include <bits/stdc++.h>
using namespace std;
const int V = 200000;
const long long inf = 1LL << 60;
long long t[V + 1];
int main()
{
    int n;
    long long c, ans = -inf;
    cin >> n >> c;
    fill(t + 1, t + V + 1, -inf);
    for (int i = 1; i <= n; ++i)
    {
        int a, b, w;
        cin >> a >> b >> w;
        long long v = -inf;
        for (int j = b; j; j -= j & -j)
            v = max(v, t[j]);
        long long f = w;
        if (v != -inf)
            f = max(f, v + w - c * (i - 1));
        ans = max(ans, f);
        for (int j = a; j <= V; j += j & -j)
            t[j] = max(t[j], f + c * i);
    }
    cout << ans;
}
