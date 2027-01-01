#include <bits/stdc++.h>
using namespace std;
map<vector<int>, int> cnt;
int main()
{
    int n, m, ans = 0;
    cin >> n >> m;
    while (n--)
    {
        vector<int> d;
        int x, g = 0, sign = 0;
        scanf("%d", &x);
        for (int j = 1; j < m; ++j)
        {
            int y;
            scanf("%d", &y);
            int t = y - x;
            if (!sign && t)
                sign = t > 0 ? 1 : -1;
            g = gcd(g, abs(t));
            d.push_back(t);
            x = y;
        }
        if (g)
            for (int &t : d)
                t = t / g * sign;
        ans = max(ans, ++cnt[d]);
    }
    cout << cnt.size() << " " << ans;
}
