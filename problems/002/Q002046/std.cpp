#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int cnt[N], a[N], b[N];
char s[N];
int main()
{
    int n, m, q;
    scanf("%d%d%d%s", &n, &m, &q, s + 1);
    int c = 0, u = 0, v = 0;
    for (int i = 1; i <= n; ++i)
    {
        c = (10 * c + (s[i] <= '9' ? s[i] - '0' : 0)) % m;
        u = (10 * u + (s[i] == 'A')) % m;
        v = (10 * v + (s[i] == 'B')) % m;
    }
    for (int x = 0; x < 10; ++x)
        for (int y = 0; y < 10; ++y)
        {
            if (x == y)
                continue;
            if (s[1] == '0' || (s[1] == 'A' && !x) || (s[1] == 'B' && !y))
                continue;
            int r = (c + u * x + v * y) % m;
            if (!cnt[r])
                a[r] = x, b[r] = y;
            ++cnt[r];
        }
    while (q--)
    {
        int t;
        scanf("%d", &t);
        if (cnt[t])
            printf("%d %d %d\n", cnt[t], a[t], b[t]);
        else
            puts("0 -1 -1");
    }
}
