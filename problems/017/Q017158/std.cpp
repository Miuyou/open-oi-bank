#include <bits/stdc++.h>
using namespace std;
int l[20], r[20], w[20], m;
long long f[1010], g[1010];
void add(int c, int v)
{
    for (int j = c; j <= m; ++j)
        g[j] = max(g[j], f[j - c] + v);
}
int main()
{
    int n;
    cin >> n >> m;
    while (n--)
    {
        int k;
        cin >> k;
        copy(f, f + m + 1, g);
        for (int i = 1; i <= k; ++i)
        {
            cin >> l[i] >> r[i] >> w[i];
            int c = r[i] - l[i] + 1;
            add(c, w[i]);
            for (int j = 1; j < i; ++j)
            {
                int t = max(0, min(r[i], r[j]) - max(l[i], l[j]) + 1);
                add(c + r[j] - l[j] + 1 - t, w[i] + w[j]);
            }
        }
        copy(g, g + m + 1, f);
    }
    cout << f[m];
}
