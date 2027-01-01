#include <bits/stdc++.h>
using namespace std;
void writeint(__int128 x)
{
    if (x < 0)
    {
        putchar('-');
        x = -x;
    }
    if (x >= 10)
        writeint(x / 10);
    putchar(char(x % 10 + '0'));
}
int main()
{
    int n;
    cin >> n;
    long long x = 0;
    __int128 s = 0;
    while (n--)
    {
        char c;
        int d;
        scanf(" %c%d", &c, &d);
        if (c == 'R')
            x += d;
        if (c == 'L')
            x -= d;
        if (c == 'U')
            s += (__int128)x * d;
        if (c == 'D')
            s -= (__int128)x * d;
    }
    writeint(s < 0 ? -s : s);
}
