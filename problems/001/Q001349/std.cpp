#include <bits/stdc++.h>
using namespace std;
string a[200005];
struct Reader
{
    int file, pos;
} f[200005];

int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int j = 1; j <= n; ++j)
        cin >> a[j];
    while (q--)
    {
        char c;
        int i;
        cin >> c >> i;
        if (c == 'O')
        {
            cin >> f[i].file;
            f[i].pos = 0;
            continue;
        }
        if (c == 'C')
        {
            f[i].file = 0;
            continue;
        }
        int j = f[i].file;
        if (!j)
            cout << "CLOSED\n";
        else if (f[i].pos == (int)a[j].size())
            cout << "EOF\n";
        else
        {
            cout << a[j][f[i].pos] << '\n';
            if (c == 'G')
                ++f[i].pos;
        }
    }
}
