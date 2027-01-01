#include <bits/stdc++.h>
using namespace std;
double f[2][205][205];
int main()
{
    int n, cnt[4] = {};
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        ++cnt[x];
    }
    for (int c = 0; c <= cnt[3]; ++c)
    {
        int p = c & 1;
        for (int b = 0; b + c <= n; ++b)
        {
            for (int a = 0; a + b + c <= n; ++a)
            {
                if (!a && !b && !c)
                    continue;
                double x = n;
                if (a)
                    x += a * f[p][b][a - 1];
                if (b)
                    x += b * f[p][b - 1][a + 1];
                if (c)
                    x += c * f[p ^ 1][b + 1][a];
                f[p][b][a] = x / (a + b + c);
            }
        }
    }
    printf("%.12f\n", f[cnt[3] & 1][cnt[2]][cnt[1]]);
}
