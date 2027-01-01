#include <bits/stdc++.h>
using namespace std;
const int N = 260;
int w[N][N], p[N];
long long c[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
            scanf("%d", &w[i][j]);
    }
    for (int k = 1; k <= n; ++k)
    {
        bool changed = false;
        for (int i = 1; i <= n; ++i)
        {
            int x = p[i];
            for (int j = 1; j <= n; ++j)
            {
                long long z = c[x] + w[i][j] - w[i][x];
                if (z > c[j])
                {
                    c[j] = z;
                    changed = true;
                }
            }
        }
        if (!changed)
        {
            cout << accumulate(c + 1, c + n + 1, 0LL) << "\n";
            for (int j = 1; j <= n; ++j)
                cout << c[j] << " ";
            return 0;
        }
    }
    cout << -1;
}
