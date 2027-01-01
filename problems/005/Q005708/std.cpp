#include <bits/stdc++.h>
using namespace std;
const int N = 510, M = 3010;
int n, m, x[M], y[M], w[M];
long long d[N];
bool check(int k)
{
    fill(d + 1, d + n + 1, 0);
    for (int i = 1; i <= n; ++i)
    {
        bool flag = 0;
        for (int j = 1; j <= m; ++j)
        {
            long long t = d[x[j]] + w[j] - k;
            if (t > d[y[j]])
            {
                d[y[j]] = t;
                flag = 1;
            }
        }
        if (!flag)
            return true;
    }
    return false;
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
        cin >> x[i] >> y[i] >> w[i];
    int l = 0, r = 1000000000;
    while (l < r)
    {
        int mid = (l + r) / 2;
        if (check(mid))
            r = mid;
        else
            l = mid + 1;
    }
    cout << l;
}
