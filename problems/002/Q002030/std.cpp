#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int a[3010];
bool seen[N];
int main()
{
    int n, l, r;
    cin >> n >> l >> r;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    int d = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j < i; ++j)
        {
            int x = abs(a[i] - a[j]);
            if (!x)
            {
                cout << "0 -1";
                return 0;
            }
            seen[x] = true;
            d = max(d, x);
        }
    }
    int cnt = 0, pos = -1;
    for (int m = max(l, n); m <= r; ++m)
    {
        bool ok = true;
        for (int j = m; j <= d; j += m)
        {
            if (seen[j])
            {
                ok = false;
                break;
            }
        }
        if (ok)
        {
            if (pos == -1)
                pos = m;
            ++cnt;
        }
    }
    cout << cnt << ' ' << pos;
}
