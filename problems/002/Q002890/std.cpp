#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int tr[N][26], cnt[N], ed[N], tot;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        char op;
        string s;
        cin >> op >> s;
        int x = 0, d = 0;
        if (op == '+')
            d = 1;
        if (op == '-')
            d = -1;
        for (char c : s)
        {
            int k = c - 'a';
            if (!tr[x][k])
            {
                if (!d)
                {
                    x = 0;
                    break;
                }
                tr[x][k] = ++tot;
            }
            x = tr[x][k];
            cnt[x] += d;
        }
        if (d)
            ed[x] += d;
        else
            printf("%d %d\n", ed[x], cnt[x] - ed[x]);
    }
}
