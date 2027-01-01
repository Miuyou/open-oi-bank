#include <bits/stdc++.h>
using namespace std;
const int N = 20010;
long long f[N], g[N];
int main()
{
    int n, c;
    cin >> n >> c;
    for (int i = 1; i <= n; ++i)
    {
        int k;
        cin >> k;
        copy(f, f + c + 1, g);
        while (k--)
        {
            int w, v;
            cin >> w >> v;
            for (int j = w; j <= c; ++j)
                g[j] = max(g[j], f[j - w] + v);
        }
        copy(g, g + c + 1, f);
    }
    cout << f[c];
}
