#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
char s[N];
int tr[N][26], len[N], fail[N], cnt[N], born[N];

int get(int u, int i)
{
    while (s[i - 1 - len[u]] != s[i])
        u = fail[u];
    return u;
}

int main()
{
    cin >> (s + 1);
    int n = strlen(s + 1), tot = 1, last = 1;
    len[0] = -1;
    for (int i = 1; i <= n; ++i)
    {
        int c = s[i] - 'a', u = get(last, i);
        if (!tr[u][c])
        {
            int v = ++tot;
            len[v] = len[u] + 2;
            if (len[v] == 1)
                fail[v] = 1;
            else
                fail[v] = tr[get(fail[u], i)][c];
            tr[u][c] = born[i] = v;
        }
        last = tr[u][c];
        ++cnt[last];
    }
    for (int i = tot; i >= 2; --i)
        cnt[fail[i]] += cnt[i];
    for (int i = 1; i <= n; ++i)
    {
        if (born[i])
            printf("1 %d\n", cnt[born[i]]);
        else
            puts("0 0");
    }
}
