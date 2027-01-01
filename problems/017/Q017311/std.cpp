#include <bits/stdc++.h>
using namespace std;
const int N = 14, inf = 1000000000;
int c[N][3][3], f[1 << N][3];
int main()
{
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i)
    {
        string s;
        cin >> s;
        int l = s.size();
        for (int x = 0; x < 3; ++x)
            fill(c[i][x], c[i][x] + 3, inf);
        for (int t = 0; t < l; ++t)
        {
            int x = s[t] - 'a', y = s[(t + l - 1) % l] - 'a';
            c[i][x][y] = min(c[i][x][y], t);
        }
    }
    int m = (1 << n) - 1, ans = inf;
    for (int h = 0; h < 3; ++h)
    {
        for (int s = 0; s <= m; ++s)
            fill(f[s], f[s] + 3, inf);
        f[0][h] = 0;
        for (int s = 0; s < m; ++s)
        {
            for (int i = 0; i < n; ++i)
                if (!(s >> i & 1))
                {
                    int t = s | (1 << i);
                    for (int x = 0; x < 3; ++x)
                    {
                        for (int y = 0; y < 3; ++y)
                        {
                            f[t][y] = min(f[t][y], f[s][x] + c[i][x][y]);
                        }
                    }
                }
        }
        ans = min(ans, f[m][h]);
    }
    cout << (ans == inf ? -1 : ans);
}
