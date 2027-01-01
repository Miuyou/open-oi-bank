#include <bits/stdc++.h>
using namespace std;
bool f[5010], g[5010];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= min(n, m); ++i)
    {
        int x;
        cin >> x;
        x = (x % m + m) % m;
        copy(f, f + m, g);
        g[x] = 1;
        for (int j = 0; j < m; ++j)
            if (f[j])
                g[(j + x) % m] = 1;
        copy(g, g + m, f);
        if (f[0])
        {
            cout << i;
            return 0;
        }
    }
    cout << -1;
}
