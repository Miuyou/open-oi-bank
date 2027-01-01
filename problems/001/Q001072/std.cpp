#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    while (n--)
    {
        string s;
        cin >> s;
        char c = s[1];
        if (c == '\\')
        {
            if (s[2] == 'n')
                c = '\n';
            else if (s[2] == 't')
                c = '\t';
            else if (s[2] == '0')
                c = '\0';
            else
                c = s[2];
        }
        cout << (int)c << '\n';
    }
}
