#include <bits/stdc++.h>
using namespace std;
int r[1510], c[1510], x[1510], y[1510];
char a[1510][1510];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> r[i];
    for (int i = 1; i <= m; ++i)
        cin >> c[i];
    for (int i = 1; i <= n; ++i)
        scanf("%s", a[i] + 1);
    long long ans = -1;
    for (int t = 0; t <= 1; ++t)
    {
        long long sum = 0;
        bool ok = true;
        for (int j = 1; j <= m; ++j)
        {
            y[j] = t ^ (a[1][j] - '0');
            if (y[j])
                sum += c[j];
        }
        for (int i = 1; i <= n; ++i)
        {
            x[i] = y[1] ^ (a[i][1] - '0');
            if (x[i])
                sum += r[i];
            for (int j = 1; j <= m; ++j)
                if ((x[i] ^ y[j]) != a[i][j] - '0')
                    ok = false;
        }
        if (ok && (ans < 0 || sum < ans))
            ans = sum;
    }
    cout << ans;
}
