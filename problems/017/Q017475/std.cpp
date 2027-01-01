#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
const long long inf = 1LL << 60;
long long f[2][N];
int q[2][N], l[2] = {1, 1}, r[2];
int main()
{
    int n, L, R;
    cin >> n >> L >> R;
    f[1][0] = -inf;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        cin >> x;
        int j = i - L;
        for (int b = 0; b < 2; ++b)
        {
            if (j >= 0 && f[b][j] != -inf)
            {
                while (l[b] <= r[b] && f[b][q[b][r[b]]] <= f[b][j])
                    --r[b];
                q[b][++r[b]] = j;
            }
            while (l[b] <= r[b] && q[b][l[b]] < i - R)
                ++l[b];
        }
        f[0][i] = f[1][i] = -inf;
        if (l[0] <= r[0])
        {
            long long t = f[0][q[0][l[0]]];
            f[0][i] = t + x;
            f[1][i] = t + 2 * x;
        }
        if (l[1] <= r[1])
            f[1][i] = max(f[1][i], f[1][q[1][l[1]]] + x);
    }
    if (f[1][n] == -inf)
        cout << "Impossible";
    else
        cout << f[1][n];
}
