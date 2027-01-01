#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
string s, mid, post;
int l[N], r[N], st[N];
void dfs(int x)
{
    if (islower(s[x]))
        mid += s[x];
    else
    {
        mid += '(';
        dfs(l[x]);
        mid += s[x];
        dfs(r[x]);
        mid += ')';
    }
    post += s[x];
}
int main()
{
    cin >> s;
    int top = 0;
    for (int i = (int)s.size() - 1; i >= 0; --i)
    {
        if (!islower(s[i]))
        {
            l[i] = st[top--];
            r[i] = st[top--];
        }
        st[++top] = i;
    }
    dfs(0);
    cout << mid << "\n"
         << post;
}
