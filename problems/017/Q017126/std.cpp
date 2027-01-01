#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
long long f[50010];
int main()
{
    int n, s = 0;
    long long c, sum = 0;
    cin >> n >> c;
    while (n--)
    {
        int w, a, b;
        cin >> w >> a >> b;
        sum += b;
        fill(f + s + 1, f + s + w + 1, inf);
        s += w;
        for (int j = s; j >= w; --j)
            if (f[j - w] != inf)
                f[j] = min(f[j], f[j - w] + a - b);
    }
    long long ans = inf;
    for (int j = 0; j <= s; ++j)
        if (f[j] != inf)
            ans = min(ans, sum + f[j] + c * abs(2 * j - s));
    cout << ans;
}
