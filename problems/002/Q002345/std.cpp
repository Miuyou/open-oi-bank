#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
long long f[2][N];
int main()
{
    int n, c;
    cin >> n >> c;
    for (int i = 1; i <= n; ++i)
    {
        int w, v;
        cin >> w >> v;
        int p = i & 1;
        for (int j = c; j >= 0; --j)
        {
            f[p][j] = f[p ^ 1][j];
            if (j >= w)
                f[p][j] = max(f[p][j], f[p][j - w] + v);
        }
    }
    cout << f[n & 1][c];
}
