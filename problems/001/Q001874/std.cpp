#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int ch[N][2], tot, cnt[N], ed[N], a[N];
char s[N];
int main()
{
    int n, m, d = 0;
    cin >> n >> m;
    cnt[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%s", s);
        int x = 0, j = 0;
        while (s[j])
        {
            int c = s[j++] - '0';
            if (!ch[x][c])
            {
                ch[x][c] = ++tot;
                cnt[j]++;
            }
            x = ch[x][c];
        }
        ed[j]++;
    }
    for (int i = 1; i <= m; ++i)
    {
        int x;
        cin >> x;
        a[x]++;
        d = max(d, x);
    }
    int left = 0;
    for (int i = 1; i <= d; ++i)
    {
        left = 2 * left + 2 * (cnt[i - 1] - ed[i - 1]) - cnt[i];
        if (left < a[i])
        {
            puts("NO");
            return 0;
        }
        left = min(m, left - a[i]);
    }
    puts("YES");
}
