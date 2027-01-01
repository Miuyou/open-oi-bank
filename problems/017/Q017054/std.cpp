#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int a[N];
long long f[N][4];
int main()
{
    int n, c;
    cin >> n >> c;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    sort(a + 1, a + n + 1);
    for (int i = 1; i <= n; ++i)
    {
        for (int t = 2; t <= 3; ++t)
        {
            f[i][t] = 1LL << 60;
            if (i < t)
                continue;
            int d = a[i] - a[i - t + 1];
            if (i == t)
                f[i][t] = d;
            else
            {
                for (int u = 2; u <= 3; ++u)
                    f[i][t] = min(f[i][t], f[i - t][u] + d + (u != t ? c : 0));
            }
        }
    }
    cout << min(f[n][2], f[n][3]);
}
