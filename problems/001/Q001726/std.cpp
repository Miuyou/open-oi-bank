#include <bits/stdc++.h>
using namespace std;
const int N = 400000 + 10;
int val[N], pos[N], ans[N], top, cnt;
string s;
int rankOf(char c)
{
    if (c == '!')
        return 4;
    if (c == '&')
        return 3;
    if (c == '|')
        return 2;
    if (c == '>')
        return 1;
    return 0;
}
void calc()
{
    int p = pos[cnt--], b = val[top--];
    char c = s[p];
    if (c == '!')
        ans[p] = !b;
    else
    {
        int a = val[top--];
        if (c == '&')
            ans[p] = a && b;
        if (c == '|')
            ans[p] = a || b;
        if (c == '>')
            ans[p] = !a || b;
    }
    val[++top] = ans[p];
}
int main()
{
    cin >> s;
    int n = s.size();
    for (int i = 0; i < n; ++i)
    {
        char c = s[i];
        if (c == '0' || c == '1')
            val[++top] = c - '0';
        else if (c == '(' || c == '!')
            pos[++cnt] = i;
        else if (c == ')')
        {
            while (s[pos[cnt]] != '(')
                calc();
            cnt--;
        }
        else
        {
            while (cnt)
            {
                int a = rankOf(s[pos[cnt]]), b = rankOf(c);
                if (a < b || (a == b && c == '>'))
                    break;
                calc();
            }
            pos[++cnt] = i;
        }
    }
    while (cnt)
        calc();
    cout << val[1] << "\n";
    for (int i = 0; i < n; ++i)
        if (rankOf(s[i]))
            cout << ans[i];
    cout << "\n";
}
