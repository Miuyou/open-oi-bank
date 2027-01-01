#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 20;
int f[N], g[N], w[20];
int main()
{
    int n, c;
    cin >> n >> c;
    for (int i = 0; i < n; ++i)
        cin >> w[i];
    int all = (1 << n) - 1;
    fill(f + 1, f + all + 1, n + 1);
    for (int s = 0; s < all; ++s)
    {
        for (int i = 0; i < n; ++i)
        {
            if (s >> i & 1)
                continue;
            int a = f[s], b = g[s], t = s | (1 << i);
            if (!a || b + w[i] > c)
                a++, b = w[i];
            else
                b += w[i];
            if (a < f[t] || (a == f[t] && b < g[t]))
                f[t] = a, g[t] = b;
        }
    }
    cout << f[all] << " " << g[all];
}
