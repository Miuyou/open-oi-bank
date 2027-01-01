#include <bits/stdc++.h>
using namespace std;
int cnt[2][200005];
bool need[2][200005];
int main()
{
    int n, m;
    cin >> n >> m;
    need[0][1] = need[1][1] = true;
    for (int i = 1; i <= n; ++i)
    {
        int use[2], x, y;
        cin >> use[0] >> use[1] >> x >> y;
        for (int j = 0; j < 2; ++j)
            if (use[j])
            {
                ++cnt[j][x];
                if (y)
                    need[j][y] = true;
            }
    }
    for (int j = 0; j < 2; ++j)
    {
        int miss = 0, rep = 0;
        for (int i = 1; i <= m; ++i)
        {
            if (need[j][i] && !cnt[j][i])
                ++miss;
            if (cnt[j][i] > 1)
                ++rep;
        }
        cout << miss << ' ' << rep << '\n';
    }
}
