#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s;
    int q;
    cin >> s >> q;
    while (q--)
    {
        char x;
        cin >> x;
        if (s.find(x) != string::npos)
            cout << x;
        else if (x == 'C' && s.find('I') != string::npos)
            cout << 'I';
        else if (s.size() == 1)
            cout << s[0];
        else
            cout << '?';
    }
}
