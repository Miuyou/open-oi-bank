#include <bits/stdc++.h>
using namespace std;
int v[105][105][105];
long long x[105][105], y[105][105], z[105][105];

int main()
{
    int a, b, c;
    cin >> a >> b >> c;
    for (int i = 1; i <= a; ++i)
    {
        for (int j = 1; j <= b; ++j)
        {
            for (int k = 1; k <= c; ++k)
            {
                scanf("%d", &v[i][j][k]);
                x[j][k] += v[i][j][k];
                y[i][k] += v[i][j][k];
                z[i][j] += v[i][j][k];
            }
        }
    }
    long long best = LLONG_MIN;
    int u = 0, r = 0, t = 0;
    for (int i = 1; i <= a; ++i)
    {
        for (int j = 1; j <= b; ++j)
        {
            for (int k = 1; k <= c; ++k)
            {
                long long sum = x[j][k] + y[i][k] + z[i][j] - 2LL * v[i][j][k];
                if (sum > best)
                {
                    best = sum;
                    u = i;
                    r = j;
                    t = k;
                }
            }
        }
    }
    cout << best << ' ' << u << ' ' << r << ' ' << t;
}
