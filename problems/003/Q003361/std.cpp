#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int f[N][4];
char a[N];
vector<int> v[N];
int main()
{
    int n;
    cin >> n >> (a + 1);
    for (int i = 2; i <= n; ++i)
    {
        int p;
        cin >> p;
        v[p].push_back(i);
    }
    for (int x = n; x >= 1; --x)
    {
        fill(f[x] + 1, f[x] + 4, -1);
        if (a[x] == 'R')
            f[x][1] = 0;
        if (a[x] == 'B')
            f[x][2] = 0;
        for (int y : v[x])
        {
            int g[4] = {-1, -1, -1, -1};
            int t = max(f[y][0], f[y][3]);
            for (int s = 0; s < 4; ++s)
            {
                if (f[x][s] >= 0)
                    g[s] = f[x][s] + t;
            }
            for (int c = 1; c <= 2; ++c)
            {
                if (f[y][c] < 0)
                    continue;
                g[c] = max(g[c], f[x][0] + f[y][c]);
                if (f[x][3 - c] >= 0)
                    g[3] = max(g[3], f[x][3 - c] + f[y][c] + 1);
            }
            copy(g, g + 4, f[x]);
        }
    }
    cout << max(f[1][0], f[1][3]);
}
