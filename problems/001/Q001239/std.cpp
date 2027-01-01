#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    string s;
    cin >> n;
    getline(cin, s);
    for (int i = 1; i <= n; ++i)
    {
        getline(cin, s);
        int pos = 0;
        for (int j = 0; j < (int)s.size(); ++j)
            if (s[j] != ' ')
            {
                pos = j + 1;
                break;
            }
        if (i > 1)
            cout << " ";
        cout << pos;
    }
}
