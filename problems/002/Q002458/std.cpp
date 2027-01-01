#include <bits/stdc++.h>
using namespace std;
int typeId[200005];

int main()
{
    int n, cnt = 0;
    string types = "CILD";
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        char c;
        cin >> c;
        if (c == 'V')
        {
            int x;
            cin >> x;
            typeId[i] = typeId[x];
        }
        else if (c == 'A' || c == 'Q')
        {
            int x, y;
            cin >> x >> y;
            typeId[i] = max({1, typeId[x], typeId[y]});
            if (c == 'Q' && typeId[i] != 3)
                ++cnt;
        }
        else
            typeId[i] = types.find(c);
        cout << types[typeId[i]];
    }
    cout << '\n'
         << cnt;
}
