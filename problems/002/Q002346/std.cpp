#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
long long f[N], g[N];
int main()
{
    int n, c;
    cin >> n >> c;
    for (int i = 1; i <= n; ++i)
    {
        int p, v;
        cin >> p >> v;
        for (int j = c; j >= p / 2; --j)
        {
            g[j] = max(g[j], f[j - p / 2] + v);
            if (j < p)
                continue;
            g[j] = max(g[j], g[j - p] + v);
            f[j] = max(f[j], f[j - p] + v);
        }
    }
    cout << g[c];
}
