#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const long long inf = 1LL << 60;
vector<int> v[N];
int c[N];
char a[N];
long long f[N][2][2];
int main()
{
    int n;
    cin >> n >> (a + 1);
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    for (int i = 2; i <= n; ++i)
    {
        int p;
        cin >> p;
        v[p].push_back(i);
    }
    for (int x = n; x >= 1; --x)
    {
        for (int b = 0; b <= 1; ++b)
        {
            long long g[2] = {b * c[x], inf};
            for (int y : v[x])
            {
                long long t[2] = {inf, inf};
                for (int j = 0; j < 2; ++j)
                {
                    for (int h = 0; h < 2; ++h)
                        t[j ^ h] = min(t[j ^ h], g[j] + f[y][b][h]);
                }
                copy(t, t + 2, g);
            }
            for (int p = 0; p < 2; ++p)
                f[x][p][b] = g[(a[x] - '0') ^ p ^ b];
        }
    }
    long long ans = min(f[1][0][0], f[1][0][1]);
    if (ans == inf)
        cout << -1;
    else
        cout << ans;
}
