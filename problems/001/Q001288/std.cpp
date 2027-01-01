#include <bits/stdc++.h>
using namespace std;
int a[5010];
bool on[1000010];
int main()
{
    int m, n;
    cin >> m >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        on[a[i]] = true;
    }
    int cnt = 0, eq = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
        {
            int x = a[i], y = a[j], z = (2 * x - y + m) % m;
            if (y < z && on[z])
                ++cnt;
        }
    if (m % 3 == 0)
    {
        int w = m / 3;
        for (int i = 0; i < w; ++i)
            if (on[i] && on[i + w] && on[i + 2 * w])
                ++eq;
    }
    cout << cnt - 2 * eq << " " << cnt << "\n";
}
