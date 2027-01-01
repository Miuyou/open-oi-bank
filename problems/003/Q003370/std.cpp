#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 16;
int ban[16], f[N];
bool ok[N];
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int x, y;
        cin >> x >> y;
        ban[x - 1] |= 1 << (y - 1);
        ban[y - 1] |= 1 << (x - 1);
    }
    ok[0] = 1;
    for (int s = 1; s < (1 << n); ++s)
    {
        int b = s & -s, x = __builtin_ctz(b);
        ok[s] = ok[s ^ b] && !(s & ban[x]);
        f[s] = n;
        for (int t = s; t; t = (t - 1) & s)
        {
            if ((t & b) && ok[t])
                f[s] = min(f[s], f[s ^ t] + 1);
        }
    }
    cout << f[(1 << n) - 1];
}
