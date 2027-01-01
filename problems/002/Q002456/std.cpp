#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        int p, c;
        char t;
        cin >> p >> c >> t;
        bool addr = t == 'V' || (t == 'R' && !p);
        cout << addr << ' ' << !c << '\n';
    }
}
