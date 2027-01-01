#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
char s[N], a[2 * N];
int h[2 * N], L[2 * N], R[2 * N];

int main()
{
    int n, m;
    cin >> n >> m;
    int w = 2 * m - 1;
    fill(L + 1, L + w + 1, 1);
    fill(R + 1, R + w + 1, w);
    int ans = 0, t = 0, l = 0, b = 0, r = 0;
    for (int i = 1; i <= n; ++i)
    {
        int c;
        cin >> (s + 1) >> c;
        for (int j = 1; j <= m; ++j)
        {
            a[2 * j - 1] = s[j];
            if (j < m)
                a[2 * j] = (j == c ? '#' : '.');
        }
        int x = 1;
        for (int j = 1; j <= w; ++j)
        {
            if (a[j] == '#')
            {
                h[j] = 0;
                L[j] = 1;
                x = j + 1;
            }
            else
            {
                ++h[j];
                L[j] = max(L[j], x);
            }
        }
        int y = w;
        for (int j = w; j >= 1; --j)
        {
            if (a[j] == '#')
            {
                R[j] = w;
                y = j - 1;
                continue;
            }
            R[j] = min(R[j], y);
            int u = i - h[j] + 1, v = L[j] / 2 + 1, z = (R[j] + 1) / 2;
            if (v > z)
                continue;
            int area = h[j] * (z - v + 1);
            if (area > ans || (area == ans && tie(u, v, i, z) < tie(t, l, b, r)))
            {
                ans = area;
                tie(t, l, b, r) = tie(u, v, i, z);
            }
        }
    }
    cout << ans << " " << t << " " << l << " " << b << " " << r << "\n";
    return 0;
}
