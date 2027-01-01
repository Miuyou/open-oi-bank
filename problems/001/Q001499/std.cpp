#include <bits/stdc++.h>
using namespace std;
const int P = 1000000007, inf = 1000000000;
int f[2] = {0, inf}, cnt[2] = {1, 0};
int main()
{
    string s;
    cin >> s;
    for (int i = (int)s.size() - 1; i >= -1; --i)
    {
        int b = i < 0 ? 0 : s[i] - '0';
        int g[2] = {inf, inf}, ways[2] = {};
        for (int c = 0; c <= 1; ++c)
        {
            if (f[c] == inf)
                continue;
            for (int d = -1; d <= 1; ++d)
            {
                int t = b + c - d;
                if (t % 2)
                    continue;
                int v = t / 2, x = f[c] + abs(d);
                if (x < g[v])
                {
                    g[v] = x;
                    ways[v] = cnt[c];
                }
                else if (x == g[v])
                    ways[v] = (ways[v] + cnt[c]) % P;
            }
        }
        copy(g, g + 2, f);
        copy(ways, ways + 2, cnt);
    }
    cout << f[0] << " " << cnt[0] << "\n";
}
