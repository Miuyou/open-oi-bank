#include <bits/stdc++.h>
using namespace std;
double f[2005];
int main()
{
    int n, m;
    long long a, b;
    cin >> n >> m >> a >> b;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            long long x = i * a, y = j * b;
            f[j] = 1 + (x * f[j] + y * f[j - 1]) / (x + y);
        }
    }
    printf("%.12f\n", f[m]);
}
