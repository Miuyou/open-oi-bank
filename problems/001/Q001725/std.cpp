#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
list<char> a;
list<char>::iterator p[N];
int main()
{
    int m, q;
    cin >> m >> q;
    for (int i = 1; i <= m; ++i)
        p[i] = a.end();
    while (q--)
    {
        int i;
        char op, c;
        cin >> op >> i;
        if (op == 'W')
        {
            cin >> c;
            a.insert(p[i], c);
        }
        else if (op == 'L')
        {
            if (p[i] != a.begin())
                --p[i];
        }
        else if (p[i] != a.end())
            ++p[i];
    }
    for (char c : a)
        cout << c;
}
