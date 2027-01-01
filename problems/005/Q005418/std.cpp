#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
int tr[N][2], ed[N], tot, ans[N], k;
int main()
{
    int n;
    string s;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s;
        int x = 0;
        for (char c : s)
        {
            int y = c - '0';
            if (!tr[x][y])
                tr[x][y] = ++tot;
            x = tr[x][y];
        }
        ed[x] = i;
    }
    cin >> s;
    int x = 0;
    for (char c : s)
    {
        x = tr[x][c - '0'];
        if (!x)
        {
            puts("-1");
            return 0;
        }
        if (ed[x])
        {
            ans[++k] = ed[x];
            x = 0;
        }
    }
    if (x)
    {
        puts("-1");
        return 0;
    }
    for (int i = 1; i <= k; ++i)
        printf("%d ", ans[i]);
}
