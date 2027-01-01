#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    priority_queue<pair<int, int>> q;
    long long water = 0, ans = 0;
    while (n--)
    {
        int c, v, d;
        cin >> c >> v >> d;
        if (c)
            q.push({v, c});
        water -= d;
        while (water < 0)
        {
            if (q.empty())
            {
                cout << -1;
                return 0;
            }
            auto [x, h] = q.top();
            q.pop();
            long long k = min(1LL * h, (-water + x - 1) / x);
            ans += k;
            water += k * x;
            if (k < h)
                q.push({x, h - k});
        }
    }
    cout << ans << " " << water;
}
