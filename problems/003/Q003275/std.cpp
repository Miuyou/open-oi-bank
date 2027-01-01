#include <bits/stdc++.h>
using namespace std;
const int N = 151;
long long f[N][N][N];
int x[1060], y[1060], z[1060];
int main()
{
    int a, b, c;
    cin >> a >> b >> c;
    for (int i = 1; i <= a + 2 * b + 4 * c; ++i)
        cin >> x[i] >> y[i] >> z[i];
    for (int i = 0; i <= a; ++i)
    {
        for (int j = 0; j <= b; ++j)
        {
            for (int k = 0; k <= c; ++k)
            {
                if (i + j + k == 0)
                    continue;
                int p = i + 2 * j + 4 * k;
                long long &v = f[i][j][k];
                v = -(1LL << 60);
                if (i)
                    v = max(v, f[i - 1][j][k] + x[p]);
                if (j)
                    v = max(v, f[i][j - 1][k] + y[p]);
                if (k)
                    v = max(v, f[i][j][k - 1] + z[p]);
            }
        }
    }
    cout << f[a][b][c];
}
