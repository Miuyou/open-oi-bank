#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
char s[N];
int x[N], cnt[N], pos[N], len[N], last[N];
vector<int> ask[N];
int main()
{
    int n, q;
    scanf("%d%d", &n, &q);
    scanf("%s", s + 1);
    int b = sqrt(q);
    for (int i = 1; i <= q; ++i)
    {
        int d;
        scanf("%d%d", &x[i], &d);
        if (d <= b)
            ask[d].push_back(i);
        else
        {
            for (int j = x[i]; j <= n; j += d)
            {
                if (s[j] == 'R')
                {
                    pos[i] = j;
                    break;
                }
                cnt[i] += s[j] == '*';
            }
        }
    }
    for (int d = 1; d <= b; ++d)
        if (!ask[d].empty())
        {
            for (int i = n; i >= 1; --i)
            {
                if (s[i] == 'R')
                {
                    len[i] = 0;
                    last[i] = i;
                }
                else
                {
                    len[i] = (s[i] == '*') + (i + d <= n ? len[i + d] : 0);
                    last[i] = i + d <= n ? last[i + d] : 0;
                }
            }
            for (int i : ask[d])
            {
                cnt[i] = len[x[i]];
                pos[i] = last[x[i]];
            }
        }
    for (int i = 1; i <= q; ++i)
        printf("%d %d\n", cnt[i], pos[i]);
}
