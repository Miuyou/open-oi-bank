#include <bits/stdc++.h>
using namespace std;
long double a[255][255], x[255];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int k, h, b;
        cin >> k >> h >> b;
        long long s = h;
        for (int j = 1; j <= n; ++j)
        {
            int w;
            cin >> w;
            s += w;
            a[i][j] = -w;
        }
        a[i][k] += s;
        a[i][n + 1] = 1LL * h * b;
    }
    for (int i = 1; i <= n; ++i)
    {
        int p = i;
        for (int j = i + 1; j <= n; ++j)
            if (abs(a[j][i]) > abs(a[p][i]))
                p = j;
        swap(a[p], a[i]);
        for (int j = i + 1; j <= n; ++j)
        {
            long double t = a[j][i] / a[i][i];
            for (int k = i; k <= n + 1; ++k)
                a[j][k] -= t * a[i][k];
        }
    }
    for (int i = n; i >= 1; --i)
    {
        long double s = a[i][n + 1];
        for (int j = i + 1; j <= n; ++j)
            s -= a[i][j] * x[j];
        x[i] = s / a[i][i];
    }
    for (int i = 1; i <= n; ++i)
        printf("%.12Lf%c", x[i], i == n ? '\n' : ' ');
}
