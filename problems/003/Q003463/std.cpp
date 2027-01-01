#include <bits/stdc++.h>
using namespace std;
int l[4005], r[4005];
double f[2005];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int t = 1; t <= n + m; ++t)
        cin >> l[t] >> r[t];
    f[0] = 1;
    for (int i = 0; i <= n; ++i)
    {
        for (int j = 0; j <= m; ++j)
        {
            int t = i + j;
            if (!t)
                continue;
            if (i - j < l[t] || i - j > r[t])
                f[j] = 0;
            else
                f[j] = (i * f[j] + (j ? j * f[j - 1] : 0)) / t;
        }
    }
    printf("%.12f\n", f[m]);
}
