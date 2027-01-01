#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
const long long INF = 1LL << 60;
long long f[N][2];
int p[N], c[N];
string a[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 2; i <= n; ++i)
    {
        char t;
        cin >> p[i] >> a[i] >> t >> c[i];
        if (t == 'W')
            f[i][0] = INF;
        if (t == 'S')
            f[i][1] = INF;
    }
    for (int i = n; i > 1; --i)
    {
        for (int t = 0; t < 2; ++t)
        {
            long long best = INF;
            for (char x : a[i])
            {
                if (x == 'R')
                    best = min(best, f[i][t]);
                if (x == 'C')
                    best = min(best, f[i][0]);
                if (x == 'V')
                    best = min(best, f[i][1] + c[i]);
            }
            f[p[i]][t] = min(INF, f[p[i]][t] + best);
        }
    }
    if (f[1][1] == INF)
        cout << -1;
    else
        cout << f[1][1];
}
