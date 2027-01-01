#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s;
    cin >> s;
    int len = 0, pos = 0, ans = 0;
    char pre = '-';
    for (int i = 0; i < (int)s.size(); ++i)
    {
        char c = tolower(s[i]);
        if (c == '-')
            len = 0;
        else if (c == pre)
            len++;
        else
            len = 1;
        pre = c;
        if (len > ans)
        {
            ans = len;
            pos = i - len + 2;
        }
    }
    cout << pos << " " << ans;
}
