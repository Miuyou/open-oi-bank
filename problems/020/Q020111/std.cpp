#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    map<int, pair<int, int>> best;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        for (int j = 0;; ++j, x /= 10)
        {
            auto &[cost, cnt] = best[x];
            if (!cnt || j < cost)
            {
                cost = j;
                cnt = 1;
            }
            else if (j == cost)
                ++cnt;
            if (!x)
                break;
        }
    }
    int ans = INT_MAX;
    long long ways = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        for (int j = 0;; ++j, x /= 10)
        {
            auto it = best.find(x);
            if (it != best.end())
            {
                auto [cost, cnt] = it->second;
                if (cost + j < ans)
                {
                    ans = cost + j;
                    ways = 0;
                }
                if (cost + j == ans)
                    ways += cnt;
            }
            if (!x)
                break;
        }
    }
    cout << ans << " " << ways << "\n";
}
