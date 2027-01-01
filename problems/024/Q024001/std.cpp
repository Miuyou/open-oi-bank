#include <bits/stdc++.h>
using namespace std;

bool accept(long long d, int t, int u)
{
    if (d <= 0)
        return true;
    long long h = (d - 1) / t + 1;
    return h <= 20 && u < (1 << (20 - h));
}
uint32_t s;
void draw()
{
    s ^= s << 13;
    s ^= s >> 17;
    s ^= s << 5;
}

int a[1000010], p[2], low[2], at[2];
int main()
{
    int n, q, x, t, c;
    cin >> n >> q >> x >> t >> c >> s;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int j = 0; j < 2; ++j)
        p[j] = x, low[j] = a[x];
    for (int i = 1; i <= q; ++i)
    {
        draw();
        int dir = (s & 1) ? 1 : -1;
        int temp = max(1, t - (i - 1) / c);
        for (int j = 0; j < 2; ++j)
        {
            int y = p[j] + dir;
            if (y < 1 || y > n)
                continue;
            int d = a[y] - a[p[j]];
            if (d <= 0 || (j && accept(d, temp, s >> 12)))
            {
                p[j] = y;
                if (a[y] < low[j])
                    low[j] = a[y], at[j] = i;
            }
        }
    }
    for (int j = 0; j < 2; ++j)
        cout << low[j] << " " << at[j] << " " << a[p[j]] << "\n";
}
