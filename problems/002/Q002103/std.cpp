#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        char op;
        string s;
        cin >> op >> s;
        int pre = 0;
        for (char &c : s)
        {
            int x = c - '0';
            c = '0' + (x ^ pre);
            pre = op == 'F' ? x : c - '0';
        }
        cout << s << "\n";
    }
}
