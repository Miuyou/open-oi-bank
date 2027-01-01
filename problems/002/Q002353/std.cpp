#include <bits/stdc++.h>
using namespace std;
const int N = 20010;
int f[N], g[N];
int main()
{
    int n, c;
    cin >> n >> c;
    f[0] = 1000000000;
    for (int j = 1; j <= c; ++j)
        f[j] = -1;
    for (int i = 1; i <= n; ++i)
    {
        int k;
        cin >> k;
        fill(g, g + c + 1, -1);
        while (k--)
        {
            int w, v;
            cin >> w >> v;
            for (int j = w; j <= c; ++j)
                g[j] = max(g[j], min(f[j - w], v));
        }
        copy(g, g + c + 1, f);
    }
    cout << f[c];
}
