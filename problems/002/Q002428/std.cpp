#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        int m, version = 17, opt = 0;
        bool debug = false;
        cin >> m;
        while (m--)
        {
            string s;
            cin >> s;
            if (s[1] == 's')
                version = stoi(s.substr(s.size() - 2));
            else if (s[1] == 'O')
                opt = s.back() - '0';
            else
                debug = s == "-g";
        }
        cout << version << ' ' << opt << ' ' << debug << '\n';
    }
}
