#include <bits/stdc++.h>
using namespace std;
bool can[6][6];
map<string, int> cnt;
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        string t;
        cin >> t;
        int x = t[0] - 'a', y = t[1] - 'a';
        can[x][y] = can[y][x] = true;
    }
    long long ans = 0;
    while (n--)
    {
        string s, key;
        cin >> s;
        for (int i = 0; i < 6; ++i)
            for (int j = i; j < 6; ++j)
                if (!can[i][j])
                {
                    for (char x : s)
                        if (x - 'a' == i || x - 'a' == j)
                            key += x;
                    key += '#';
                }
        ans += cnt[key]++;
    }
    cout << cnt.size() << " " << ans << "\n";
}
