#include <bits/stdc++.h>
using namespace std;
int main()
{
    int T;
    cin >> T;
    while (T--)
    {
        int a, b, c;
        string s, ans;
        cin >> a >> b >> c >> s;
        pair<int, int> cost[4] = {{a, 0}, {b, 0}, {2 * a, 0}, {c, a > 0 ? 1 : 0}};
        pair<int, int> best = {0, 0};
        for (char ch : s)
        {
            auto cur = cost[ch - 'A'];
            if (cur > best)
            {
                best = cur;
                ans.clear();
            }
            if (cur == best)
                ans += ch;
        }
        cout << best.first << " " << best.second << " " << ans << "\n";
    }
}
