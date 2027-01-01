#include <bits/stdc++.h>
using namespace std;
const int N = 1510;
int c[N], cnt[N], id[N], ans[N], inf[N];
long long p[N], q[N];
bool same[N];
int main()
{
    int m, n;
    cin >> m >> n;
    for (int j = 1; j <= n; ++j)
        cin >> c[j];
    for (int i = 1; i <= m; ++i)
    {
        long long b;
        cin >> b;
        for (int j = 1; j <= n; ++j)
        {
            int a;
            cin >> a;
            if (c[j] <= 0 || a <= 0)
                continue;
            ++cnt[j];
            if (!id[j] || b * q[j] < p[j] * a)
            {
                id[j] = i;
                p[j] = b;
                q[j] = a;
                same[j] = 0;
            }
            else if (b * q[j] == p[j] * a)
                same[j] = 1;
        }
    }
    for (int j = 1; j <= n; ++j)
    {
        if (!id[j] || same[j])
            continue;
        ++ans[id[j]];
        if (cnt[j] == 1)
            ++inf[id[j]];
    }
    for (int i = 1; i <= m; ++i)
        cout << ans[i] << " " << inf[i] << "\n";
}
