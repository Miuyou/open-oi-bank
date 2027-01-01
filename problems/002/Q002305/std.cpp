#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
long long f[30];
int main()
{
    int n;
    cin >> n;
    fill(f, f + 30, -inf);
    long long ans = -inf;
    while (n--)
    {
        int a, v;
        cin >> a >> v;
        long long x = 0;
        for (int j = 0; j < 30; ++j)
            if (a >> j & 1)
                x = max(x, f[j]);
        x += v;
        ans = max(ans, x);
        for (int j = 0; j < 30; ++j)
            if (a >> j & 1)
                f[j] = max(f[j], x);
    }
    cout << ans;
}
