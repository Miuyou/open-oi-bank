#include <bits/stdc++.h>
using namespace std;
char a[26];
int main()
{
    int n, q;
    string s;
    cin >> n >> q >> s;
    for (int i = 0; i < 26; ++i)
        a[i] = 'a' + i;
    while (q--)
    {
        int op;
        cin >> op;
        if (op == 1)
        {
            char x, y;
            cin >> x >> y;
            for (char &c : a)
                if (c == x)
                    c = y;
        }
        else
        {
            int i;
            cin >> i;
            cout << a[s[i - 1] - 'a'] << "\n";
        }
    }
}
