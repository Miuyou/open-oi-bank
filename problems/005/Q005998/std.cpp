#include <bits/stdc++.h>
using namespace std;
int f[110], g[110];
int main()
{
    string s;
    int m;
    cin >> s >> m;
    int z = 0;
    for (char c : s)
    {
        int d = c - '0';
        copy(f, f + m, g);
        for (int r = 0; r < m; ++r)
            if (f[r])
            {
                int x = (10 * r + d) % m;
                g[x] = max(g[x], f[r] + 1);
            }
        if (d)
            g[d % m] = max(g[d % m], 1);
        else
            z = 1;
        copy(g, g + m, f);
    }
    int best = max(f[0], z);
    if (best)
        cout << s.size() - best;
    else
        cout << -1;
}
