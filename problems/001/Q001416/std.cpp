#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, s, a, b, c, ans = 0, u = 0, v = 0, w = 0;
    cin >> n >> s >> a >> b >> c;
    for (int z = 0; z <= min(c, n); ++z)
    {
        int d = s - 8 * z - 3 * (n - z);
        if (d < 0 || d % 2)
            continue;
        int y = d / 2, x = n - z - y;
        if (x < 0 || x > a || y > b)
            continue;
        if (!ans)
        {
            u = x;
            v = y;
            w = z;
        }
        ans++;
    }
    cout << ans;
    if (ans)
        cout << "\n"
             << u << " " << v << " " << w;
}
