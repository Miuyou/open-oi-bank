#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], w[N], l[N], r[N], rem[N];
long long f[N][3];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int p;
        cin >> p;
        if (!p)
            continue;
        if (!l[p])
            l[p] = i;
        else
            r[p] = i;
    }
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int x = n; x >= 1; --x)
    {
        int u = l[x], v = r[x], s = rem[u] + rem[v] + 1;
        rem[x] = s % 3;
        fill(f[x], f[x] + 3, -1);
        for (int i = 0; i <= rem[u]; ++i)
            if (f[u][i] >= 0)
            {
                for (int j = 0; j <= rem[v]; ++j)
                    if (f[v][j] >= 0)
                    {
                        int b = i + j + a[x];
                        long long sum = f[u][i] + f[v][j];
                        if (s < 3)
                            f[x][b] = max(f[x][b], sum);
                        else
                        {
                            for (int t = 0; t <= 3; ++t)
                            {
                                if (t > b || 3 - t > s - b)
                                    continue;
                                f[x][b - t] = max(f[x][b - t], sum + (t == 1 ? w[x] : 0));
                            }
                        }
                    }
            }
    }
    cout << *max_element(f[1], f[1] + 3);
}
