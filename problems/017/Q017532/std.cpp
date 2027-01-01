#include <bits/stdc++.h>
using namespace std;
const int M = 500001;
bitset<M> f;
int c[M + 1];
int main()
{
    int n, q, s = 0;
    cin >> n >> q;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int w;
        cin >> w;
        s += w;
        f |= f << w;
    }
    for (int i = 0; i <= s; ++i)
        c[i + 1] = c[i] + f[i];
    while (q--)
    {
        int l, r, k;
        cin >> l >> r >> k;
        if (c[s + 1] < k)
        {
            cout << -1 << "\n";
            continue;
        }
        int a = 0, b = max(l, s);
        while (a < b)
        {
            int d = (a + b) / 2;
            int x = max(0, l - d), y = min(s, r + d);
            if (x <= y && c[y + 1] - c[x] >= k)
                b = d;
            else
                a = d + 1;
        }
        cout << a << "\n";
    }
}
