#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, d;
    cin >> n >> d;
    long long f[2] = {1, 0};
    for (int j = 0; j < 60; ++j)
    {
        int x = n >> j & 1, y = d >> j & 1;
        long long g[2] = {};
        for (int c = 0; c < 2; ++c)
        {
            for (int b = 0; b <= x; ++b)
            {
                int u = b + y + c;
                if ((u & 1) <= x)
                    g[u / 2] += f[c];
            }
        }
        f[0] = g[0];
        f[1] = g[1];
    }
    cout << f[0];
}
