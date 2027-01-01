#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
bool f[N];
int g[N];
int main()
{
    int n, c, p;
    cin >> n >> c >> p;
    f[0] = 1;
    g[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int w;
        cin >> w;
        for (int j = c; j >= w; --j)
        {
            f[j] = f[j] || f[j - w];
            g[j] = (g[j] + g[j - w]) % p;
        }
    }
    while (!f[c])
        c--;
    cout << c << " " << g[c];
}
