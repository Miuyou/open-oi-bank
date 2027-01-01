#include <bits/stdc++.h>
using namespace std;
int typeId[200005];

int main()
{
    int n, q, tot = 2;
    cin >> n >> q;
    map<pair<int, int>, int> tab;
    for (int i = 1; i <= n; ++i)
    {
        char c;
        cin >> c;
        if (c == 'I')
            typeId[i] = 1;
        else if (c == 'C')
            typeId[i] = 2;
        else if (c == 'A')
        {
            int x;
            cin >> x;
            typeId[i] = typeId[x];
        }
        else
        {
            int x, y;
            cin >> x >> y;
            int &v = tab[{typeId[x], typeId[y]}];
            if (!v)
                v = ++tot;
            typeId[i] = v;
        }
    }
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        cout << (typeId[x] == typeId[y] ? "YES\n" : "NO\n");
    }
}
