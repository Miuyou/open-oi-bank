#include <bits/stdc++.h>
using namespace std;
int days[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
int get(int t)
{
    int y = t / 12, m = t % 12 + 1;
    if (m == 2 && (y % 400 == 0 || (y % 4 == 0 && y % 100 != 0)))
        return 29;
    return days[m];
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        int y, m, d, k;
        scanf("%d%d%d%d", &y, &m, &d, &k);
        int t = 12 * y + m - 1, u = t + k, a = min(d, get(u));
        for (int i = 1; i <= min(k, 48); ++i)
            d = min(d, get(t + i));
        printf("%d %d %d %d\n", u / 12, u % 12 + 1, a, d);
    }
}
