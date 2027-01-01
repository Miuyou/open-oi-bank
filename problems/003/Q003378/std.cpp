#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 8;
const int inf = 1000000000;
int f[N], g[N];
int main()
{
    int n, m;
    cin >> n >> m;
    int all = 1 << m;
    fill(f + 1, f + all, inf);
    while (n--)
    {
        string row;
        cin >> row;
        int a = 0;
        for (int j = 0; j < m; ++j)
            if (row[j] == '#')
                a |= 1 << j;
        fill(g, g + all, inf);
        for (int t = 0; t < all; ++t)
        {
            if (t & ~a)
                continue;
            int u = a ^ t, h = 0;
            for (int j = 0; j < m; ++j)
            {
                if ((u >> j & 1) && (!j || !(u >> (j - 1) & 1)))
                    h++;
            }
            for (int s = 0; s < all; ++s)
                g[t] = min(g[t], f[s] + h + __builtin_popcount(t & ~s));
        }
        copy(g, g + all, f);
    }
    cout << *min_element(f, f + all);
}
