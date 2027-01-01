#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long f[N][3];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            int x;
            cin >> x;
            f[i][j] = -1;
            if (x == -1)
                continue;
            for (int k = 0; k < 3; ++k)
            {
                if (j != k && f[i - 1][k] != -1)
                    f[i][j] = max(f[i][j], f[i - 1][k] + x);
            }
        }
    }
    cout << max({f[n][0], f[n][1], f[n][2]});
}
