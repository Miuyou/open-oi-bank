#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, t, m;
    cin >> n >> t >> m;
    int cnt = 0, sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        int w, x, y, a;
        cin >> w >> x >> y >> a;
        if (a && x <= t && y <= m)
        {
            ++cnt;
            sum += w;
        }
    }
    cout << cnt << ' ' << sum;
}
