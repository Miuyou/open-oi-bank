#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, pos = 0;
    long long s, d = 0, ans = 1LL << 60;
    cin >> n >> s;
    for (int i = 1; i <= n; ++i)
    {
        int a, b;
        cin >> a >> b;
        s += a;
        d += b;
        if (s < 0)
        {
            cout << -1 << " " << i;
            return 0;
        }
        if (d && s / d < ans)
        {
            ans = s / d;
            pos = i;
        }
    }
    cout << ans << " " << pos;
}
