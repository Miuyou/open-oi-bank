#include <bits/stdc++.h>
using namespace std;
struct Card
{
    int id;
    int box[4];
    string word;
};
int main()
{
    int T;
    cin >> T;
    while (T--)
    {
        char init, op;
        int i, j, x, y, d;
        string s;
        cin >> init >> op >> i >> j >> x >> y >> d >> s;
        if (op == 'A')
        {
            cout << "COMPILE\n";
            continue;
        }
        if (init == 'U' && i != j)
        {
            cout << "UNSET\n";
            continue;
        }
        int v[4] = {};
        if (init == 'P')
        {
            v[0] = x;
            v[1] = y;
        }
        v[i] = d;
        Card a = {x, {1, 2, 3, 4}, s};
        Card b = {0, {}, "-"};
        a.box[j] = v[j];
        if (op == 'E')
            b.box[j] = a.box[j];
        else
            b = a;
        cout << b.id;
        for (int k = 0; k < 4; ++k)
            cout << ' ' << b.box[k];
        cout << ' ' << b.word << '\n';
    }
}
