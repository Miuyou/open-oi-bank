#include <bits/stdc++.h>
using namespace std;
long long len[200005];

int main()
{
    int n, q, id = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> len[i];
    bool write = false;
    while (q--)
    {
        char c;
        cin >> c;
        if (c == 'C')
            id = 0;
        else if (c == 'D')
        {
            int k;
            cin >> k;
            if (id && write)
                len[id] += k;
        }
        else
        {
            cin >> id;
            write = c != 'R';
            if (c == 'W' || (c == 'A' && len[id] < 0))
                len[id] = 0;
            if (c == 'R' && len[id] < 0)
                id = 0;
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            cout << ' ';
        cout << len[i];
    }
}
