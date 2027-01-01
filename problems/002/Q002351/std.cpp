#include <bits/stdc++.h>
using namespace std;
const int N = 310;
long long f[N][N];
int main()
{
    int n, x, y;
    cin >> n >> x >> y;
    for (int i = 1; i <= n; ++i)
    {
        int a, b, v;
        cin >> a >> b >> v;
        for (int j = x; j >= 0; --j)
        {
            for (int k = y; k >= 0; --k)
            {
                if (j >= a)
                    f[j][k] = max(f[j][k], f[j - a][k] + v);
                if (k >= b)
                    f[j][k] = max(f[j][k], f[j][k - b] + v);
            }
        }
    }
    cout << f[x][y];
}
