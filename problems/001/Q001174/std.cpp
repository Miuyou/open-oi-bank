#include <bits/stdc++.h>
using namespace std;
int seconds(int h, int m, int s)
{
    return 3600 * h + 60 * m + s;
}
int gap(int x, int y)
{
    if (y > x)
        return y - x;
    return 86400 + y - x;
}
void show(long long t)
{
    cout << t / 86400 << ' ';
    t %= 86400;
    cout << t / 3600 << ' ' << t / 60 % 60 << ' ' << t % 60;
}
int main()
{
    int n, last = 0, cnt = 0;
    long long total = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int h, m, s;
        cin >> h >> m >> s;
        int v = seconds(h, m, s);
        if (i > 1)
        {
            if (v <= last)
                ++cnt;
            total += gap(last, v);
        }
        last = v;
    }
    cout << cnt << '\n';
    show(total);
}
