#include <bits/stdc++.h>
using namespace std;
const int N = 8000 + 10;
int head[N], len[N], nxt[N], tot;
long long key[N], s[N];
int main()
{
    int m, q;
    cin >> m >> q;
    while (q--)
    {
        int op, v;
        long long x;
        cin >> op >> x;
        int h = x % m, p = head[h], pre = 0;
        while (p && key[p] != x)
        {
            pre = p;
            p = nxt[p];
        }
        if (op == 2)
        {
            cout << s[p] << " " << len[h] << "\n";
            continue;
        }
        cin >> v;
        if (!p)
        {
            if (!v)
                continue;
            p = ++tot;
            key[p] = x;
            s[p] = v;
            nxt[p] = head[h];
            head[h] = p;
            len[h]++;
        }
        else
        {
            s[p] += v;
            if (!s[p])
            {
                if (pre)
                    nxt[pre] = nxt[p];
                else
                    head[h] = nxt[p];
                len[h]--;
            }
        }
    }
}
