#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int a[N], w[N];
long long b[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        cin >> b[i];
        b[i] = -b[i];
    }
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        cin >> w[i];
        b[a[i]] += w[i];
    }
    for (int i = 1; i <= m; ++i)
    {
        if (b[i] < 0)
        {
            cout << "-1 0";
            return 0;
        }
    }
    int p = 1, h = n + 1, cnt = 0;
    for (int r = 1; r <= n; ++r)
    {
        b[a[r]] -= w[r];
        while (b[a[r]] < 0)
        {
            b[a[p]] += w[p];
            ++p;
        }
        if (p > 1)
        {
            int len = r - p + 2;
            if (len < h)
            {
                h = len;
                cnt = 1;
            }
            else if (len == h)
                ++cnt;
        }
    }
    cout << h - 1 << " " << cnt;
}
