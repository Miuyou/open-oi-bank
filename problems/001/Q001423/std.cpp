#include <bits/stdc++.h>
using namespace std;
int days[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
string s;
bool check(int x)
{
    for (int i = 7; i >= 0; --i)
    {
        if (s[i] != '?' && s[i] - '0' != x % 10)
            return 0;
        x /= 10;
    }
    return 1;
}
int main()
{
    int l, r, cnt = 0, a = 0, b = 0;
    cin >> l >> r >> s;
    for (int y = l; y <= r; ++y)
    {
        bool leap = y % 400 == 0 || (y % 4 == 0 && y % 100 != 0);
        days[2] = 28 + leap;
        for (int m = 1; m <= 12; ++m)
            for (int d = 1; d <= days[m]; ++d)
            {
                int x = y * 10000 + m * 100 + d;
                if (!check(x))
                    continue;
                if (!cnt)
                    a = x;
                b = x;
                cnt++;
            }
    }
    cout << cnt;
    if (cnt)
        cout << "\n"
             << a << " " << b;
}
