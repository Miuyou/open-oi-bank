#include <bits/stdc++.h>
using namespace std;
int main()
{
    int m, q, out = 0, err = 0;
    cin >> m >> q;
    while (q--)
    {
        string c;
        cin >> c;
        if (c == "O")
            cin >> out;
        else if (c == "E")
            cin >> err;
        else if (c == "2>&1")
            err = out;
        else
            out = err;
    }
    cout << out << ' ' << err;
}
