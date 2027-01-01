#include <bits/stdc++.h>
using namespace std;
char s[1000010];
int main()
{
    int n, m;
    scanf("%d%d%s", &n, &m, s);
    long long x = 0, pw = 1 % m;
    for (int i = 0; i < n; ++i)
    {
        x = (x * 10 + s[i] - '0') % m;
        pw = pw * 10 % m;
    }
    int best = m, cnt = 0, pos = 0;
    for (int i = 0; i < n; ++i)
    {
        if (x < best)
        {
            best = x;
            cnt = 1;
            pos = i;
        }
        else if (x == best)
            ++cnt;
        int d = s[i] - '0';
        x = (10 * x + d - d * pw) % m;
        if (x < 0)
            x += m;
    }
    cout << best << ' ' << cnt << ' ' << pos;
}
