#include <bits/stdc++.h>
using namespace std;
int days(int y, int m)
{
    int d[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m == 2 && (y % 400 == 0 || (y % 4 == 0 && y % 100 != 0)))
        return 29;
    return d[m];
}
int s[405][8];
long long sum(long long x, int w)
{
    return x / 400 * s[400][w] + s[x % 400][w];
}
int main()
{
    int d, q, w = 0;
    cin >> d >> q;
    for (int y = 1; y <= 400; ++y)
    {
        for (int i = 1; i <= 7; ++i)
            s[y][i] = s[y - 1][i];
        for (int m = 1; m <= 12; ++m)
        {
            int t = days(y, m);
            if (t >= d)
                s[y][(w + d - 1) % 7 + 1]++;
            w = (w + t) % 7;
        }
    }
    while (q--)
    {
        long long l, r;
        int k;
        cin >> l >> r >> k;
        cout << sum(r, k) - sum(l - 1, k) << "\n";
    }
}
