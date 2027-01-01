#include <bits/stdc++.h>
using namespace std;
int st[1000010];
int main()
{
    string s;
    cin >> s;
    int top = 0, ans = 0, c = 0;
    st[0] = -1;
    for (int i = 0; i < (int)s.size(); ++i)
    {
        char x = s[i];
        if (x == '(' || x == '[' || x == '{')
        {
            st[++top] = i;
            continue;
        }
        char y = x == ')' ? '(' : x == ']' ? '['
                                           : '{';
        if (!top || s[st[top]] != y)
        {
            top = 0;
            st[0] = i;
        }
        else
        {
            int len = i - st[--top];
            if (len > ans)
            {
                ans = len;
                c = 0;
            }
            if (len == ans)
                ++c;
        }
    }
    cout << ans << " " << c;
}
