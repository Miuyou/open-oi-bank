#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s;
    cin >> s;
    stack<char> a;
    int ans = 0;
    for (char c : s)
    {
        if (c == '(' || c == '[')
            a.push(c);
        else if (a.empty())
            ans++;
        else
        {
            if (a.top() != (c == ')' ? '(' : '['))
            {
                cout << -1;
                return 0;
            }
            a.pop();
        }
    }
    cout << ans + a.size();
}
