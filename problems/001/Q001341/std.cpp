#include <bits/stdc++.h>
using namespace std;
struct Book
{
    int version, value;
} book[200005];
struct Note
{
    int pos, version;
} p[200005];

int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        cin >> book[i].value;
    while (q--)
    {
        char op;
        int i, x;
        cin >> op >> i;
        if (op == 'Q')
        {
            int j = p[i].pos;
            if (!j)
                cout << "EMPTY\n";
            else if (p[i].version != book[j].version)
                cout << "OLD\n";
            else
                cout << book[j].value << '\n';
            continue;
        }
        cin >> x;
        if (op == 'P')
            p[i] = {x, book[x].version};
        if (op == 'C')
            p[i] = p[x];
        if (op == 'W' || op == 'N')
        {
            book[i].value = x;
            if (op == 'N')
                ++book[i].version;
        }
    }
}
