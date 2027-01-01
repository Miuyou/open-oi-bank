#include <bits/stdc++.h>
using namespace std;
bool used[26];
int main()
{
    string s;
    cin >> s;
    stack<char> a;
    for (int i = 0; i < (int)s.size(); ++i)
    {
        char c = s[i];
        if (c == ')')
        {
            while (a.top() != '(')
            {
                used[a.top() - 'a'] = 0;
                a.pop();
            }
            a.pop();
        }
        else
        {
            if (c != '(')
            {
                if (used[c - 'a'])
                {
                    cout << i + 1;
                    return 0;
                }
                used[c - 'a'] = 1;
            }
            a.push(c);
        }
    }
    cout << 0;
}
