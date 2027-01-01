#include <bits/stdc++.h>
using namespace std;
long double f[1505];
int main()
{
    int n, m;
    long long a, b;
    cin >> n >> m >> a >> b;
    for (int j = 1; j <= m; ++j)
        f[j] = j * b;
    for (int i = 1; i <= n; ++i)
    {
        f[0] = i * a;
        for (int j = 1; j <= m; ++j)
            f[j] = (i * f[j] + j * f[j - 1] + max(i * a, j * b)) / (i + j);
    }
    printf("%.12Lf\n", f[m]);
}
