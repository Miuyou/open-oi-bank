#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const long long inf = 1LL << 60;
int w[N], l[N], r[N];
long long f[N][2], a[N];
vector<int> v[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int p;
        cin >> p;
        if (p)
            v[p].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int i = 1; i <= n; ++i)
        cin >> l[i];
    for (int i = 1; i <= n; ++i)
        cin >> r[i];
    for (int x = n; x >= 1; --x)
    {
        int m = 0, c = 0;
        long long sum = 0;
        for (int y : v[x])
        {
            if (f[y][0] == -inf)
            {
                if (f[y][1] == -inf)
                {
                    cout << "NONE";
                    return 0;
                }
                sum += f[y][1] + w[y];
                ++c;
            }
            else
            {
                sum += f[y][0];
                if (f[y][1] != -inf)
                    a[++m] = f[y][1] + w[y] - f[y][0];
            }
        }
        sort(a + 1, a + m + 1, greater<long long>());
        f[x][0] = f[x][1] = -inf;
        for (int j = 0; j <= m; ++j)
        {
            if (j)
                sum += a[j];
            for (int t = 0; t <= 1; ++t)
            {
                if (l[x] <= t + c + j && t + c + j <= r[x])
                    f[x][t] = max(f[x][t], sum);
            }
        }
    }
    if (f[1][0] == -inf)
        cout << "NONE";
    else
        cout << f[1][0];
}
