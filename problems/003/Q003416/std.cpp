#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
struct node
{
    int c, h[10], v;
} f[2], g[2];
void add(int &x, int y)
{
    x = (x + y) % mod;
}
int main()
{
    string s;
    cin >> s;
    f[1].c = 1;
    for (char ch : s)
    {
        memset(g, 0, sizeof g);
        for (int p = 0; p <= 1; ++p)
        {
            int hi = p ? ch - '0' : 9;
            for (int x = 0; x <= hi; ++x)
            {
                node &t = g[p && x == hi];
                add(t.c, f[p].c);
                add(t.v, f[p].v);
                add(t.h[x], f[p].c);
                for (int d = 0; d <= 9; ++d)
                {
                    add(t.h[d], f[p].h[d]);
                    if (d > x)
                        add(t.v, f[p].h[d]);
                }
            }
        }
        copy(g, g + 2, f);
    }
    cout << (f[0].v + f[1].v) % mod;
}
