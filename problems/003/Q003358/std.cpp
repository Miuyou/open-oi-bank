#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N], f[N];
long long w[N], g[N];
int main()
{
    int n;
    long long b;
    cin >> n >> b;
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int i = 2; i <= n; ++i)
        cin >> p[i];
    fill(g + 1, g + n + 1, b + 1);
    for (int i = n; i >= 1; --i)
    {
        if (w[i] + g[i] <= b)
            g[i] += w[i];
        else
        {
            f[i]++;
            g[i] = w[i];
        }
        if (i > 1)
        {
            int x = p[i];
            f[x] += f[i];
            g[x] = min(g[x], g[i]);
        }
    }
    cout << f[1];
}
